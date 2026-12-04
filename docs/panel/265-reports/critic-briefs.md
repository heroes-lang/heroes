# Panel 265, the completeness critic, pass 1: the briefs

Read 2026-12-03 in `.claude/worktrees/lane-chain` at `cb8cd742d` plus the lane's
uncommitted roadmap changes, from the drafts in `lane-chain-scratch/265-briefs/`.
No verdict on the proposal. Every command below was run from the tree's root
that day; nothing was built, no `heroes` was run, and no file was written but
this one. Scratch scripts: `/private/tmp/claude-501/s/669661926440/scratchpad/closure.py`.

## What matched

**20 numbers re-run, 20 matched.** The design.md grep printed 16 lines at the 16
listed line numbers; `grep -c -i backend spec/heroes-spec.md` printed 0; the seven
emitter words printed 133, 44, 31, 57, 39, 193, 16; `compiler/ir/` 36 files and
11,569 lines; `compiler/emit/` 191 and 47,404; direct `use` lines 0; clang 23 lines
in 13 files; examples 55 and 23 (also 23 with `[[:space:]]` in place of `\s`/`\b`);
the seed 383,918; the runtime 155,137 over 182 files.

**Citations opened that say what the brief says**: design.md 625-634, 700,
859 (in §3.1, heading at 727), 866-875, 879-880, 886-888, 4265-4270, 4804;
`sed -n 4208p` (item 14, declaration visibility) and `4265p` (item 15, QBE);
3976-3980 (item 8) and 4113-4116 (item 11); 3615-3625 (Part 6's falsifier rule);
lines 634 and 867 both say *Part 7 item 14*; ROADMAP row 87 M-online-compiler and
row 91 M-standalone-compiler; `M-online-compiler.md:40-46`;
`M-latency-ceiling.md:41`; `tests/harness/layout_top.hero` holds `PARSER` (:132);
`.claude/rules/module-shape.md:69` § The top of the compiler's tree;
`M-qbe-backend.md:7` *an assertion no artifact tests*; issue 938's body says what
the brief says it says; feature 813's body holds *a slot's lifetime is precisely
where the C emitter's convention stops being the only possible answer* (body
lines 16-19); scheduling.md's entry of 2026-12-03 records *never*.
`gh issue list --milestone M-qbe-backend --state all` prints 938 and 813 only, so
the brief names every issue homed there.

## Findings, ordered by how much they would mislead a judge

### 1. The spec names clang as the FFI's checker; "names no backend" rests on one word

The lane's reason for seating no spec-warden and no llm-ergonomist is
*`spec/heroes-spec.md` names no backend* (`grep -c -i backend`, 0).

- `grep -c -i clang spec/heroes-spec.md` prints **1**: spec § 13, lines 413-414,
  *"clang checks every result type, constant and record field against that
  header"*. `grep -c -i header` prints 10, all in § 13 and after.
- So the language's specification promises the very check §3.2 gives as the
  reason QBE was refused as primary. A code generator whose path leaves out
  clang breaks a spec sentence, not only a design.md sentence.
- `.claude/skills/panel/SKILL.md:33-34`: *"A question that looks internal but
  has a sentence in the spec behind it is a full panel."* The brief says what
  the lane gives up is said in the synthesis. It does not say that the spec
  holds a sentence behind the question.
- No brief hands any seat spec § 13. The ffi-pragmatist's point 1 asks it to
  find the header check in emitted C, and the spec states the check outright.

Other words tried in the spec: `C11` 0, `emit` 0, `emitted C|generated C|into C`
0, `wasm` 0, `#line` 0, `code generat` 0.

### 2. Q-B's "0 direct `use` lines" holds, but the transitive answer the brief calls unrun is yes, and it took under a second

`python3 -I .../closure.py <tree>` follows every `use` line breadth-first from the
36 modules of `compiler/ir/` plus `compiler/ir.hero`, resolving `use x/y` to
`compiler/x/y.hero` (0 unresolved targets). It printed: **428 modules in the
closure, 4 of them under `emit/`**, and the chains:

```
emit/synth        <- check/crossing <- checker <- ir/dominators
emit/key_pointer  <- check/crossing <- checker <- ir/dominators
emit/synth_places <- emit/synth <- check/crossing <- checker <- ir/dominators
emit/worklist     <- emit/synth <- check/crossing <- checker <- ir/dominators
```

Each link was confirmed by grep: `compiler/ir/dominators.hero:38 use checker`,
`compiler/checker.hero:29 use check/crossing`, `compiler/check/crossing.hero:19-20
use emit/key_pointer`, `use emit/synth`. `grep -l '^use checker$'
compiler/ir/*.hero | wc -l` prints **12** (12 of 36 IR modules use the checker).
Six `check/` modules `use` an `emit/` module (`crossing`, `generic_calls`,
`generic_needs`, `handed`, `lock_copies`, `thread_ops`). The closure also
reaches `cli/` and `fetch/`.

What this means for the briefs:
- The compiler-engineer brief offers the `layout_top.hero` `PARSER` shape as the
  instrument a weaker sentence could rest on. On today's tree that shape would be
  red from the first run, and the brief does not say so.
- `compiler/emit/key_pointer.hero`'s header says *"A key reaching an address has
  no hash this backend can write"*, and the checker asks it through
  `check/crossing`. That is a language refusal grounded in what the C backend can
  write. It is a Q-B fact, and only one seat is asked to look.
- Only the compiler-engineer is asked to run the closure. The ffi-pragmatist and
  the historian read the "0" as given.

### 3. ffi-pragmatist point 1 looks for the header check in the emitted C, but most of it lives in `compiler/cli/` as questions put to clang

`git grep -l -F -- <flag> -- 'compiler/*.hero'` printed, by directory:

| flag | files | where |
|---|---|---|
| `ast-dump` | 18 | 17 `cli`, 1 `emit` |
| `-fsyntax-only` | 44 | 39 `cli`, 5 `emit` |
| `-fdump-record-layouts` | 5 | 4 `cli`, 1 `emit` |
| `-ast-list` | 4 | 4 `cli` |

`docs/roadmap/milestones/M-standalone-compiler.md:20-25` (measured 2026-10-26)
counts the word `"clang"` 78 times in 31 modules, 11 of those calls being
front-end-only questions (`-Xclang -ast-dump` 8 times, `-fdump-record-layouts`
twice, `-ast-list` once).

The brief asks *what of the verification a backend that never passes through a
C compiler could keep*. That excludes by construction the route the same page
reads at :72-75: *"TinyCC could replace clang as the thing that compiles and
links, and not as the oracle"*. Here that would be another code generator, with
clang kept as the FFI's oracle. If the Part 6 row's reason is *a second backend
loses the header check*, that route refutes the reason. The seat should be
asked about it, or the row's reason chosen so that the route does not refute it.

### 4. The scope of "the emitter" and "the IR" is narrower than the code

- `compiler/emit/*.hero` leaves out `compiler/emit.hero` (435 lines, its header
  reads *"The backend's front door: the IR becomes one C11 translation unit"*).
  `compiler/ir/*.hero` leaves out `compiler/ir.hero` (380 lines, the IR's own
  types). `use ir` stands 25 times in `compiler/ir/`.
- `git ls-files 'compiler/cli/*.hero' | xargs grep -lE '^use (emit|ir)(/|$)'`:
  **123 of 249** `cli/` modules, **36,728 lines**. `grep -hF clang` over `cli/`
  prints **2,777** lines. Over `cli/` plus `emit.hero` plus `ir.hero`, the seven
  words print `_Static_assert` 19, `_Generic` 1, `__builtin_classify_type` 4,
  `__typeof__` 29, `__builtin_types_compatible_p` 8, `#line` 64, overflow 9.
- Q-B's starting list ("23 lines naming clang in 13 files"), widened to
  `compiler/ir.hero` and to `clang|\bC\b|[Ee]mitter|_Noreturn` (case-sensitive),
  prints **144 lines in 24 of 37 files**: `\bC\b` 79 lines in 20 files,
  `[Ee]mitter` 52 in 17, clang 25 in 14, `_Noreturn` 2 in 2. Examples from
  `compiler/ir.hero`: `:79` *"a C function pointer in a temporary"*, `:90` *"one
  member of each C union"*, `:113` *"the C it becomes is a _Noreturn call"*,
  `:139` *"f64 only to reprint it into C"*.
- `use ir` or `use ir/` lines by directory: `emit` 98, `ir` 34, `cli` 14,
  `check` 1, top 1. So the IR has a second consumer, `cli/`, and it asks clang.

### 5. Q-D asserts the answer it asks, and leaves out what the neighbours' own pages say

The shared brief says the three rows *"stand next to this one and none is a
second backend from the IR"*. The compiler-engineer's Q-D and the
ffi-pragmatist's Q-C ask exactly that question. Facts on the pages it cites:

- `M-standalone-compiler.md:59`: among row 91's candidates is **cproc, "needing
  QBE"**. At :62-63 is **MIR's c2m**, C into a JIT, *"its output is not a native
  executable"*. A row that refuses QBE **by name** refuses one of row 91's
  candidates, a C compiler built on QBE, by accident. This bears directly on
  Q-C's "QBE alone" option.
- `M-standalone-compiler.md:50-52`: TinyCC names no `__builtin_add/sub/mul_overflow`
  and no `__builtin_classify_type`. The emitter writes those (16 and 31
  occurrences in `compiler/emit/`, from the brief's own counts). So the tcc route
  of `M-latency-ceiling.md:41` is not *the same C through another C compiler*:
  it needs a variant emission from the IR, which a plain reading of *a second
  backend from the IR* refuses. The ffi brief's point 4 says both neighbours
  "keep a C compiler in the path" and does not ask about this.
- `M-latency-ceiling.md:41-43` calls tcc *"a third witness of the seed's C beside
  clang and gcc"*. Whether gcc already compiles the emitted C is a Q-B instrument
  fact nobody is asked about. It is unrun here.
- `design.md:894`: *"`zig cc` remains interesting for future cross-compilation"*.
  This is a fourth neighbour, and Q-D does not list it.

### 6. No brief names a prior sitting or decision, though CLAUDE.md § 4 asks briefs to grep `docs/panel/` and search the issues

`git grep -l -i -E 'qbe|second backend' -- docs/panel` (reports and briefs left
out) finds six sittings. Three carry rulings this sitting unmakes or orphans:

- **Panel 019** (decision 68, *"The IR decided end-to-end... Slots, not SSA"*),
  `019:199-201`: *"The mortgage is recorded: the post-fixpoint QBE backend
  consumes the slot form via QBE's documented non-SSA path, and if it ever needs
  phi insertion, the historian's prediction dies and this decision reopens."* The
  IR's shape carries a QBE leg. This is Q-B evidence the compiler-engineer is not
  handed.
- **Panel 107**, `107:300`: a compiler-engineer prediction (*at least one
  function still exceeds 65,536 bytes of frame*) to be **"scored at
  M-qbe-backend close"**, and `107:332` *"its 65,536-byte frame row is
  M-qbe-backend's"*. Its scoring milestone was retired today. It is the same
  question as feature 813, frame size.
- **Decision 6** (`gh issue view 6`), closed 2026-08-03: *"QBE becomes a
  scheduled second backend (post-fixpoint), not 'maybe'"*, citing *Part 7 item
  14*. This is the decision being reversed, and no brief names it. Also decision
  3 (*Backend: emit C11 via clang, replacing QBE*), decision 203 (QBE as M12),
  `docs/panel/000-plan-review/README.md:40-41` (*QBE scheduled post-fixpoint*),
  and `030:24`.

### 7. The briefs count only what a second backend would cost; the benefit-side facts the tree holds are absent

`M-generated-programs.md:86-89`: *"The sixth oracle is dated rather than
promised: when M-qbe-backend exists, the same generated program through two
backends is differential testing in the full sense"*. Its correction of today
is at `:205-209`. `M-qbe-backend.md:15-21` cites Goose's contract for a second
implementation. Q-A asks for the fact that would make the refusal wrong, and the
lost differential oracle is the obvious candidate (a defect class only a second
implementation finds). The section *What a second backend would stand on* lists
seven words, two directory sizes, the seed and the runtime, all of them costs.

### 8. The proposal's diff does not cover the passages Q-C's wider option would contradict

If the row refuses every second backend, these sentences stay and contradict
it. Diff items 1-5 do not touch them: `700-701` (Part 2, *"Frontend needs a wasm
backend"*), `4804` (Part 9, the same), `880` (*"A possible future third
backend"*), `886` (*"interesting as a future backend"*). Item 15's *Later still*
clause goes with the strike.

`design.md:623` (§1.11, *"Native compilation rather than wasm — wasm cannot call
native C libraries at all"*) stands six lines above point 1 and is cited by the
ffi brief. It is not in the shared brief's "every passage found" table, because
that grep's vocabulary has no bare `wasm`. `grep -n -i wasm docs/design.md` adds
623 and 884 to the table's lines.

### 9. "23 of 55 hold a binding" mixes the runtime's own headers with real libraries

The loop re-run, splitting by the headers the `extern` lines name: **11**
directories bind only the language's own `hero_*.h` headers, **7** bind system
headers with no `link`, and **5** link an outside library. The ffi-pragmatist is
told to "take one binding" from the 23 and may take a `hero_os.h` group, which is
the runtime's own interface rather than a §1.11 binding. Issue 938's *"each would
lose the header check"* has the same mix.

### 10. Feature 813: the lane has already written an answer the compiler-engineer is asked for, and two written answers disagree

`M-qbe-backend.md:36-39` and the scheduling entry of 2026-12-03 say 813 *"is
about the C the compiler emits today, whatever the backend, and M-homed-issues
gives it its outcome"*. `M-homed-issues.md:71-72` says the same. 813's last
comment (2026-11-08) says *"The question it asks, a slot's lifetime, belongs to
the sitting of the second backend"*. The brief tells the seat neither, so its
verdict cannot say which one it confirms. Both 813 and 938 still carry the
GitHub milestone M-qbe-backend (`gh issue list --milestone M-qbe-backend`).

### 11. Smaller misstatements

- The two files the brief says to read *"rather than this paragraph"* say the
  wrong section: `M-qbe-backend.md:33` and `scheduling.md:584` say *"Part 3
  rests the IR stays clean and backend-agnostic"*. It is §1.11 (`design.md:484`
  heading, `:632`). The brief is right and the files are wrong, so a judge reads
  a contradiction.
- ffi brief: *"design.md says twice that wasm cannot call native C libraries
  (`:623`, `:888`)"*. It says so three times, `:623`, `:701` (*"wasm can't call
  native C libraries"*) and `:888`, and `:4805` says *"breaks the native-FFI
  premise"*.
- *"as items 8 and 11 do"*: `grep -n 'Left this list for Part 6'` prints five,
  `3792` (panel 119), `3978` (137), `3999` (138), `4113` (140) and `4209` (141,
  item 14 itself). The brief's claim is not false.
- *"Its counts are of 2026-09-07 and are not carried here"*: issue 938's six
  comments carry re-counts of 2026-09-10, 10-25, 11-08 and 11-10, **in lines**
  (`git grep`) where the brief counts **occurrences** (`grep -o`). For example
  the 2026-10-25 comment has `_Static_assert` 105 lines against the brief's 133
  occurrences. A seat comparing them will see two numbers for one word.
- Historian brief: `design.md:893` names *"Cython and early Haskell"* among the C
  emitters, and `M-qbe-backend.md:15-21` cites Goose's implementation notes. The
  candidate list names neither. The §3.2 QBE bullet also holds statements the
  brief's summary omits (*fuzz-tested C ABI*, *non-SSA temporaries*, *no
  headers*, *macros and inline functions unreachable*, the two reference
  implementations); *sentence by sentence* covers them if the seat reads the
  lines rather than the summary.

## The option set: routes the questions do not list

**Q-C, beyond "every second backend refused" and "QBE alone":**

- **Refuse by property, not by name**: *a code generator from the IR whose path
  leaves out clang's reading of the headers* (spec § 13:413-414). This leaves the
  tcc-dialect emission, C compiled to wasm, and a clang-as-oracle hybrid to
  their own rows. It also avoids refusing cproc-on-QBE as row 91's C compiler
  (finding 5).
- **Refuse a second code generator, and explicitly leave a second emission of C
  from the IR open** (the tcc route needs one; finding 5).
- **No Part 6 row**: record the refusal in §3.2, which exists *"so they don't get
  relitigated"* and owes no falsifier, or in Part 2's non-goals. Part 6's column
  head is *"Feature or tool"* (`design.md:3626`), and a backend is architecture.
  A Part 6 row must name what would make it wrong, which turns the author's
  *never* into *never unless X*. The brief does not name that tension, and the
  author ruled *never*, not the home.
- **QBE alone in Part 6, with `.ll` and wasm moved to §3.2's rejected list**,
  where both already stand, rather than left in Part 7.

**Q-B, beyond "withdrawn" and "weakened":**

- **Kept, and redeemed by an instrument that is not a backend**: an interpreter
  of the IR's printed form (`--dump-ir`, `compiler/cli/table.hero:115`; 58
  files under `tests/golden/ir/`) run against the binary over `tests/golden/run/`
  and the generated programs. Goose's contract (`M-qbe-backend.md:15-21`) names
  what it must preserve. This would also give back M-generated-programs' sixth
  oracle.
- **Inverted**: replaced by the true opposite commitment, *the IR is the C
  emitter's IR*. Panel 019's slots, the hoisted locals and the checker refusing
  what *"this backend"* cannot hash (finding 2) all support it. That is a
  positive claim, not a weakening.
- **The whole "three points that managed the tension" paragraph (`625-640`)
  marked as the history of QBE against C**, rather than point 1 restated.
- **The verifier as the instrument**: `compiler/ir/verify.hero` (*"GHC's Core
  Lint"*). The compiler-engineer brief offers only the `use`-chain shape, which
  is red today (finding 2).

**Q-A:** the brief offers only CLAUDE.md § 13's shape, which is about
performance. Other candidates the tree holds: a defect class only differential
testing finds (finding 7); a route that keeps the header check without C
emission (finding 3), which would remove the row's reason rather than its
conclusion; and a platform with no clang but another code generator (the ffi
brief has this one).

**Questions the sitting should ask and does not:**

- Where panel 107's prediction is scored now.
- Whether panel 019's mortgage is discharged or reopened.
- Whether decision 6 is superseded by this sitting's decision issue.
- Whether 938 closes with the sitting (`M-homed-issues.md:71`), and where 813's
  GitHub milestone goes.
