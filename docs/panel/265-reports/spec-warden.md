# Panel 265, spec-warden's report

Written as it goes, 2026-12-03, in the tree `.claude/worktrees/lane-chain` at
`9f181da26002bf6eeb660c31c7fb24fd9bd9228c` (`git log -1 --format=%H`). Every
number names its command; every command ran from that tree's root. Nothing was
built, nothing paid, no file written outside this one.

## 0. The ceiling, read today, and the count

- `grep -n '^### 1\.6' docs/design.md` finds §1.6 at `:255`; `:257-258` reads
  today: *must fit in 16384 tokens, measured by `claude-opus-5` through
  `POST /v1/messages/count_tokens`*. The brief's 16,384 is the document's.
- `./heroes-next measure spec/heroes-spec.md` (no `--refresh`, so the pinned
  `real` row and no paid call): `real 14517` (`claude-opus-5, 2026-11-30`),
  `claude-legacy 10854`, `cl100k_base 11041`, vendored spread 187; *Headroom:
  1867 against the 16384 ceiling, but the FFI floor mortgages 60 of it (panel
  030 R3), so what is measured against the ceiling is 14577*. So what is
  actually free is **1,807**, not the 1,867 the brief quotes. The brief's number
  is the command's, and the command prints the mortgage on the next line.
- **The pin is for today's bytes.** The same command exits 0 (`...; echo
  "exit $?"`), and a digest that differs from the record's withholds the
  verdict (exit 1, `tests/harness/suite_spec.hero:696`); the record's digest is
  `1a478758226c55a1` (`sed -n 40,64p compiler/measure/pinned.hero`); and `git
  diff --stat 98566c1ff HEAD -- spec/heroes-spec.md` prints nothing, the pin's
  commit being the spec's last (`git log -3 -- spec/heroes-spec.md`). 526 lines
  (`wc -l`).
- **Before = after = 14,517 real**, under every option the shared brief lists.
  This is not provisional: the binding count is measured, and its digest matches
  today's file. Section 6 says whether some option outside the brief's list
  needs a token.

## 1. Does the specification already say this? (my point 1)

Read § 13 whole (`spec/heroes-spec.md:410-527`). **The spec ties a program to
a C compiler in three places, not one**, and all three are about **reading the
header**. None is about **generating the program's code**:

- `:411-413`: *C reads a module's headers in the order its groups are
  written: one that needs another's names comes after it, and one defining
  `_GNU_SOURCE` first.* The C compiler as the header's reader.
- `:413-414`: *clang checks every result type, constant and record field
  against that header.* The one place the spec names clang (`grep -n -i clang
  spec/heroes-spec.md`, one line).
- `:449-450`: *A field is a name C reads as `s.name`: an anonymous union's or
  struct's member, or a header macro's.* A field is defined as what C reads,
  so a macro-named field (`st_mtime` over `st_mtim.tv_sec`, say) exists only
  through a C preprocessor.

Counted: `backend` 0, `wasm` 0, `qbe` 0, `C11` 0, `preprocess` 0, `macro` 1 (the
`:450` line), `inline` 1, and that one is a match arm's *inline one statement*
at `:275`, not C's `inline` (`grep -c -i -F -- <word> spec/heroes-spec.md` for
each). So the spec promises no reach to a header's `static inline` function. The
reach through a program's own `static inline` header is design.md §1.11
point 2's (`:635-641`), not the spec's.

**My answer.** § 13 promises that **clang performs the check** and that **C
reads the header**. It leaves unsaid **who generates the code**. Therefore:

- **A route with no C compiler anywhere in its path contradicts the spec**
  for every program holding an `extern` group. It falsifies `:413-414` by name,
  and `:449-450` by definition. To ship it would be a spec change, owing a
  sitting and §1.6's payment, before it is design.md's business at all. For
  this property, the refusal is the spec's first.
- **A route that keeps clang reading the headers and generates the code some
  other way** (the brief's Q-A candidate 3) contradicts no sentence of the
  spec. The macro-named field would be answered by a clang probe
  (`offsetof` through the macro), which is still C reading the header. So
  **the spec does not refuse QBE as such**. It refuses only a QBE path that
  drops clang at the boundary.
- **A program with no `extern` group** reaches no sentence of § 13. Its
  processes and files come through the runtime, which is C that clang compiles
  separately. **The spec says nothing that a clang-free generator would falsify
  for such a program.**

So the words that carry the spec's half are *clang checks* (`:413`) and *C
reads* (`:412`, `:449`). The refusal by name, QBE, is design.md's and the
author's, not the spec's.

**One coupling the sitting must not create silently.** If design.md rests a
refusal on spec § 13 (Q-C option 3), then spec § 13's word *clang* becomes
load-bearing for design.md, and **nothing checks that dependency**. `anchors`
walks only `compiler` and `tests` (`tests/harness/suite_spec.hero:929`), and
the only file quoting the sentence is one golden
(`grep -rln 'clang checks every result type' --include='*.hero' tests
compiler`: `tests/golden/fixedbugs/ffi-cstr-is-not-any-pointer.hero`). A later
token-saving edit to the spec, say *the compiler checks* in place of *clang
checks*, would unmake the refusal's anchor with every suite green. So option 3
must rest on design.md §1.11 point 3 (`:642-644`, *FFI signatures are verified
by clang against the real header*) as its home. Spec § 13 is cited only as the
reader-facing promise that the property already binds.

## 2. The burden of proof on a permanent refusal (my point 2)

### 2.1 What kind of thing a second backend is, read from the precedents

I read every *Left this list* line (`grep -n 'Left this list'
docs/design.md`, six lines, `:3792 :3978 :3999 :4113 :4129 :4209`) and each row
or paragraph it sent things to:

| Part 7 item | left at | to | what kind of thing |
|---|---|---|---|
| 1 closures | panel 119 | Part 6 `:3658` | a language form |
| 8 traits | panel 137 | Part 6 `:3657` | a language form |
| 9 a case as a value | panel 138 | Part 6 `:3656` | a language form |
| 11 a `raw` module | panel 140 | Part 6 `:3655` | a language form (a pseudo-module a program imports) |
| 12 inline blocks | panel 119 | *unplaced*, `:3728` | a language form |
| 14 `private` | panel 141 | Part 6 `:3654` | a language form |

**Every departure from Part 7 so far was a form a program writes.** Part 6 has
one row whose subject is not a form, line coverage (`:3662`), and that row says
in its own words that it is *the first row here whose subject is a tool rather
than a language form, which is why the column head above says "or tool"*
(panel 144). That tool is one a user runs, `heroes cover`. **A second backend is
neither.** CLAUDE.md § 4 names it as a class of its own when it lists what
convenes a panel: *architecture (backend, IR, tool surface)*. design.md's record
for architecture is §3.2, whose preamble is *Document these so they don't get
relitigated* (`:864`). QBE already stands there (`:866-875`), beside LLVM,
`.ll`, MIR, libgccjit, Cranelift and wasm.

**There is also a second instance of the *unplaced* form, and the brief names
only one.** Compile-time evaluation (`:3746-3770`, panel 039) is the same
shape: *examined and deliberately unplaced*, with three joint return
conditions. It came from the sitting that wrote Part 6's falsifier rule. Both
instances are language forms.

### 2.2 Why Part 6 is the wrong home here, measured rather than argued

- **CLAUDE.md § 13 reads *Anything in design.md Part 6* as a place not to go,
  for every session** (`awk '/^## 13\. Where not to go/,/^## 14\./' CLAUDE.md`).
  A Part 6 row naming QBE would tell a session working on M-standalone-compiler
  not to go where its page already goes: *cproc: Linux and FreeBSD, needing
  QBE* (`docs/roadmap/milestones/M-standalone-compiler.md:59`). A Part 6 row
  would refuse part of row 91 without that row's sitting.
- **§3.2 already holds this exact coexistence, and it costs nothing.** MIR is
  rejected as a backend at `:881`, and M-standalone-compiler weighs *MIR's c2m*
  as a C compiler on the same page (`:62` of that file, read above). A §3.2
  rejection of X as a backend is not a where-not-to-go for X as part of a C
  compiler. A Part 6 row would be.
- **Part 6's preamble does not fit.** *Most violate locality* (`:3608`) is a
  claim about what a reader of a program sees. A backend changes nothing a
  reader of a program sees.

### 2.3 But the home does not carry the burden, the rule does

If the refusal lives in §3.2, does CLAUDE.md § 12's standard still reach it?
**Yes, and design.md's own practice says so.** CL-005's title is general, *A
refusal is held to the same standard as a feature*
(`docs/records/contract/case-law.md`), and only its mechanism is written for
Part 6 rows. The document has applied panel 039's standard outside Part 6's
table three times in Parts 1 and 4, and has written falsifiers on Part 7's
deferrals besides (`grep -n -i "what would make this wrong\|panel 039's
standard\|The falsifier" docs/design.md`, 20 lines, read one by one):

- §1.12 `:681`, *What would make this wrong (§12, panel 039's standard
  applied to a principle)*;
- §4.3 `:1144`, the 128-bit width refusal, *What would make this row wrong
  ... the falsifier goes in `tests/golden/` the day it appears*;
- §4.19 `:2991`, a narrowing, *The falsifier, under CLAUDE.md § 12*, with its
  golden named;
- and in Part 7, `:4046` and `:4069` on a deferral's falsifier, and `:4318` in
  item 16's text, whose row now stands in Part 6 (`:3653`).

So **option (5) as the brief words it, §3.2 asking no falsifier, is the one
route I veto.** It would enter the most expensive kind of commitment, *never*,
in the one home that asks no proof. That is the asymmetry Part 6's rule
(`:3617-3620`) was written to close, moved one Part up. **§3.2 with the
falsifier written in the QBE bullet** is the route I would adopt. It follows
§1.12's precedent: the standard travels, and the table stays the home of
forms.

Option (7), item 12's *unplaced* form, I refuse on its own definition.
*Unplaced* means **neither refused nor deferred** (`:3728-3731`: *a permanent
refusal would refuse something a judge said yes to*). The author said *never*.
To record *never* as *not refused* is false to the author's word, and the
author reads the sittings.

### 2.4 *Never unless X*: weakening, or what a refusal means here?

I want the author's choice to be clear, so here it is in plain terms.

**Every refusal in this document is already *never unless*, by the author's own
precedence.** CLAUDE.md § Precedence ranks robustness third, above Principle 0
and the panel. The amendment of 2026-11-22 adds: *the most robust solution now
always wins, a new form included*, and *Principle 0, the spec's budget and the
spec-warden's vetoes yield to it*. So if a robustness class one day closes only
by a second code generator, the contract reopens this refusal whatever
design.md says. **A §3.2 bullet that says *never* with no falsifier would
therefore read stronger than the contract lets it be.** That is a sentence a
reader can trust and should not. **Writing the falsifier weakens nothing the
author said. It writes down where the author's own rank 3 already reaches.**

So the choice for the author:

- **(i)** *never*, the reasons, and a falsifier that is rank 3 made findable
  (the one I recommend, section 3);
- **(ii)** *never* with no falsifier, which is the author's word verbatim. I
  veto it as design.md text, under CL-005. The removal from the chain is
  untouched by my veto: it is a scheduling act, it is the author's, and it is
  already recorded (`docs/roadmap/scheduling.md`).

**What the refusal must still answer, because the feature once met a burden.**
Decision 6 (`gh issue view 6 --repo heroes-lang/heroes`) scheduled QBE on two
reasons: *one backend proves nothing about IR agnosticism*, and *preserves the
register lesson*. Neither was a Principle 0 ticket. The second is a lesson, and
the teaching process is amended by the author's instruction with no panel
(CLAUDE.md § 4). So the author may drop it, and §3.2 already says the lesson
lives in *`clang -S` and the hand-written spikes* (`:873-874`). **The first
reason is the one that binds the text.** If §1.11 point 1 is kept, design.md
asserts a claim it has just refused ever to test, and that is section 4's
question. **The refusal and Q-B are one decision.** A refusal adopted with
point 1 kept as written is a refusal whose own document calls it the end of the
only redemption of a standing claim.

## 3. Q-A, the candidates held to the rule (my point 3)

The rule (`:3615-3624`): name *the program or the compiler fact that would make
it wrong*, in a form a reader can check. Its witness goes in `tests/golden/`
for a program and in `docs/measurements/` for a measurement.

| candidate | does it name a checkable program or fact? | is it a falsifier of THIS refusal? | where its witness would live |
|---|---|---|---|
| 1. a needed program that cannot run for want of a C compiler on its target | yes: a program plus a target | **no**. What it falsifies is §3.2's *the compile toolchain is clang only* (`:893`), whose answers are cross-compilation (`zig cc`, `:894`) or row 91's in-process C compiler, neither of which is a second code generator from the IR | `docs/measurements/` |
| 2. a defect class only two implementations find (the sixth oracle) | only after the fact | **no**. Its witness needs a second implementation, and if that implementation is an IR interpreter (Q-B's offer) it argues for the interpreter, not for a code generator. If it must be a code generator, the witness needs the refused artifact built first. *A falsifier nobody can run is the thing the rule refuses* | none that can exist while the refusal stands |
| 3. clang keeps the headers, code is generated otherwise | yes: a program with an `extern` group compiled that way, whose check refuses what clang refuses today | **it falsifies the reason, not the conclusion**, which is the brief's own reading. It belongs in the bullet the way the borrow-checker row carries it (`:3640`): *produce one and this row is a cost argument*. It is not the falsifier | `tests/golden/fixedbugs/` (every binding refused today stays refused) |
| 4. a platform with another code generator and no clang | yes: name the platform | **no**, as for 1. Its answer is a C compiler on that platform. The emitter's C-only words are GCC-family builtins and C11 (`__builtin_classify_type` 31, `_Generic` 44, the brief's `grep -rhoE` over `compiler/emit`, run again), so *no clang* is not *no C* | `docs/measurements/` |

**None of the four is this refusal's falsifier.** Two falsify the clang-only
toolchain line, one cannot be run while the refusal stands, and one bounds the
reason. **The falsifier I would write** is rank 3 made findable, because that
is what would actually reopen it:

> **What would make this wrong**: a robustness class (§1.12), or a program on
> the §1.0 closure list, that the emitted C **cannot** close or express, with
> the C-level remedies tried named in `docs/measurements/`, and that a code
> generator from the IR can. Its witness is a program in `tests/golden/` that
> aborts wrongly, corrupts or cannot be built on the C route.

It names a program. A reader can check it. It can be observed **while the
refusal stands**, because the C route's failure needs no second backend to be
seen. And it is the only kind of fact that would reopen the question under the
author's own precedence. Panel 107's frame row and feature 813, a frame sized
by the whole body, are the nearest live candidates. Both are questions about
the emitted C today, and I name them as the place to look, not as evidence.

## 4. Q-B, the sentence that replaces §1.11's point 1 (my point 4)

The test I hold each option to: **does design.md, after the edit, make a claim
nothing tests?**

- **Kept, redeemed by the IR's verifier: refused.** `compiler/ir/verify.hero`
  checks well-formedness, and its own doc justifies an invariant **by the C
  emitter**: *the C emits one goto+label per block, so a block with no exit is C
  that falls through a label* (`sed -n 1,40p compiler/ir/verify.hero`). Ask it
  the question of `.claude/rules/diagnostics-and-goldens.md` § An instrument
  watches the world: *what would still pass if the thing under test were
  wrong?* An IR shaped wholly for C passes the verifier. It would hold the
  claim by an instrument that cannot see it.
- **Kept, redeemed by an interpreter of the IR's printed form: refused as a
  premise today.** No such instrument exists. The one module named like it,
  `compiler/ir/interp.hero`, is the lowering of `f"…"` (79 lines, its module
  doc), and `git ls-files | grep -i interp` lists nothing else under
  `compiler/ir/`. §1.6's payment rule (panel 046, `:330-334`) admits a
  prediction only if *that instrument exists on the day of registration*. A
  design claim deserves no looser standard than a spec token. What was
  searched, since this is a negative: `git ls-files | grep -i interp` over the
  whole tree; `git ls-files 'compiler/*.hero' 'tests/harness/*.hero' | xargs
  grep -l -i -E` for *interpreter* near *ir*, *ir interpreter*, *eval_ir* and
  *run_ir*, which printed nothing; and `./heroes-next --help`, which offers
  `--dump-ir` and no verb that runs the IR. Kept on an
  absent instrument, this is an unscored prediction with no milestone, which is
  what panel 107's row has just become (section 5).
- **Weakened to *no module under `compiler/ir/` has a `use` line naming
  `compiler/emit/`*: refused unless the closure fact stands beside it.** It is
  true in its letter: 0 direct lines (`git ls-files 'compiler/ir/*.hero' |
  xargs grep -hE '^use .*emit' | wc -l`, run again). It is false in its sense:
  the chain of `use` lines reaches four modules of `emit/`, `key_pointer`,
  `synth`, `synth_places` and `worklist`, every path entering through
  `ir/dominators`, `checker` and `check/crossing` (`python3 -I
  docs/panel/265-reports/critic-closure.py .`, run again: *modules in closure
  428 emit/ modules reached 4*). A sentence
  true by the letter and false by the sense is the worst kind a document can
  hold.
- **Withdrawn, and the passage marked as the history of QBE against C:
  adopted.** It makes no claim, so nothing is owed. The three points' preamble
  (`:625-630`) is already history (*The tension this section used to carry is
  resolved*). Point 1 becomes a sentence saying it was the reason decision 6
  scheduled a second backend, and that it is withdrawn with that backend on
  2026-12-03. Points 2 and 3 stand as they are: they are true today, and point 3
  is the boundary's check.
- **Inverted, *the IR is the C emitter's IR*: acceptable second choice** if the
  sitting wants a positive sentence. Its truth is the tree's and trivially held,
  one consumer existing. If it carries a measured fact, the four `emit/` modules
  reached through `checker`, that fact needs its command and its date beside
  it, like any measurement.

## 5. Q-E, what the ledger owes the earlier rulings

- **Panel 107's frame row** (`docs/panel/107-…:300`, *at least one `selfhost/`
  function still exceeds 65,536 bytes of frame*, instrument `-fstack-usage`
  plus the deep-recursion golden, *scored at M-qbe-backend close*). `/step` § 5
  says a prediction is **scored, or marked `lapsed`, never renewed with a new
  milestone name** (panel 046 R2; `sed -n 178,200p
  .claude/skills/step/SKILL.md`). The row is **dated** by M-qbe-backend, not
  **conditional** on it: its instrument exists today without any backend. So it
  is owed **a score**, not a lapse and not a move. Score it at the commit this
  sitting lands on; the compiler seat's brief asks it to. If it is not scored,
  write `lapsed` beneath panel 107's table with the date and the reason. **Never
  *scored at M-homed-issues close***, even though feature 813 asks the
  neighbouring question there. **Unrun by me**: the score is a build of the
  compiler's C with `-fstack-usage`, which my brief does not allow.
- **Panel 019's mortgage** (`docs/panel/019-…:199-201`, *if it ever needs phi
  insertion, the historian's prediction dies and this decision reopens*) is
  **conditional** on the backend existing. It **lapses by refusal**, and panel
  107 already wrote the precedent in its own scoring: *an antecedent that never
  happened is not scored and, under §1.6, not renewed*. The decision, slots and
  no phi, does not reopen. It stands on its other ground, the ergonomist's
  veto against phi *liftable only by measurement*. Write it as a dated line
  under panel 019's text.
- **Decision 6** is superseded by this sitting's decision issue, which names it.
  **Issue 938** closes with the commit that edits §3.2's QBE bullet, since its
  milestone is gone; its content is the historian's to judge. **Feature 813**:
  the lane's reading is the right one from my seat. A frame sized by the whole
  body is a fact about the C emitted today, whatever the backend.

## 6. The option set: does any route need a spec token?

The brief's claim is that none of its options writes a token. I hold it true of
the listed options: none edits `spec/`. **Two routes nobody listed would spend
tokens, and I would refuse both:**

- **Writing the refusal into the spec** (*a program is compiled to C by clang*,
  or similar). The reader of the spec writes programs, not backends. Under §1.2
  a sentence that changes nothing a program says buys no reduction in the
  rewrite rate, and under Principle 0 the compiler does not need it. Refused,
  at any price.
- **Making § 13 toolchain-neutral** (*the compiler checks* for *clang checks*)
  to keep rows 87 and 91 open. That one would *save* a token or two. But it
  would cut the anchor section 1 describes, and it belongs to rows 87 and 91's
  own sittings, not this one.

**For Q-D, from my seat only:** spec § 13 already binds the neighbours. Any
route of rows 87 or 91 that compiles the emitted C with something other than
clang keeps § 13 true **only if clang still performs the header check**.
Otherwise that row owes a spec change, a sitting and §1.6's payment. So this
sitting's text should refuse **a second code generator from the IR**, QBE by
name, and leave *which C compiler reads the C* to spec § 13 and to §3.2's
`:893`, where it already lives.

## 7. Verdicts on what I was asked

- **Q1, does the spec already say it?** Partly. The spec refuses a path with
  **no clang at the boundary**, through *clang checks* (`:413`) and *C reads*
  (`:412`, `:449`), for programs holding an `extern` group. It does not refuse
  QBE as such, and it says nothing a clang-free generator would falsify for a
  program with no group. The refusal by name is design.md's.
- **Q-C, home and width.** **Adopt** §3.2: QBE's bullet rewritten as *rejected
  as primary (panel 001) and as a second backend (the author, 2026-12-03)*,
  with its reasons and the falsifier of section 3. Item 15 struck in Part 7 with
  a *Left this list* line pointing at §3.2. `:880`'s *third backend* and the
  *later still* clause reconciled; `:634` and `:867`'s *item 14* repaired.
  **Width**: QBE by name, as a backend of this compiler from its IR, with the
  property (clang's reading of the headers, `:642-644`) as its reason, not as
  its scope. **Refuse** (1), a refusal of every second code generator, wider
  than the author's word and costed by nobody here. **Refuse** a Part 6 row,
  because of CLAUDE.md § 13's reach into row 91. **Refuse** (7). **Veto** (5)
  if it carries no falsifier.
- **Q-A.** **Adopt** the robustness falsifier of section 3. **Refuse**
  candidates 1, 2 and 4 as this refusal's falsifier; write 3 as the bound of
  the reason.
- **Q-B.** **Adopt** *withdrawn, marked as history*; inverted is the second
  choice. **Refuse** *kept on the verifier* and *kept on an interpreter*.
- **Q-E.** Panel 107's row **scored** (not lapsed, not moved); panel 019's
  mortgage **lapsed by refusal**, the decision not reopened; decision 6
  superseded by name.

## 8. Framing facts of the briefs found false or incomplete

- **Incomplete**: *names clang once* (shared brief) is true by `grep`, but the
  spec makes **C** the header's reader twice more (`:412`, `:449-450`, the
  second being the macro-named field). The spec's half of the property is three
  sentences, not one.
- **Incomplete**: the *unplaced* home has **two** precedents, not one. Besides
  item 12 there is compile-time evaluation (`:3746`, panel 039), written by
  the same sitting that wrote Part 6's falsifier rule.
- **Incomplete**: the headroom of 1,867 is the command's figure, and the same
  output's next clause mortgages 60 of it, so **1,807** is what is free. This
  sitting spends none of it.
- **Confirmed true**: the ceiling of 16,384 (`:257`); 14,517 real with today's
  digest; *Left this list* at six lines, `:3792` to `:4209`; items 1, 8, 9, 11
  and 14 at panels 119, 137, 138, 140 and 141; item 14 being declaration
  visibility (`:4208`) and item 15 QBE (`:4265`); `backend` 0 in the spec.

## The seat's block

- `verdict`: **approve** the §3.2 route with the falsifier of section 3 (not
  provisional: the count is measured and its digest matches today's file).
  **veto** on any text that writes *never* into design.md with no falsifier
  (option 5 as worded), under CL-005.
- `section`: design.md Part 6's preamble `:3615-3624` (panel 039) as CL-005
  generalises it; §3.2 `:864`; §1.6 `:257` and its payment rule `:326-334`;
  CLAUDE.md § 13 and § Precedence.
- `spec_token_delta`: **14,517 → 14,517 real**, measured (`./heroes-next
  measure spec/heroes-spec.md`, pin 2026-11-30, digest `1a478758226c55a1`
  matching, exit 0). Vendored maximum 11,041 → 11,041.
- `removal`: nothing from the spec, because nothing enters it, and that is not
  a problem. From design.md: Part 7 item 15's schedule, §1.11 point 1's claim,
  and `:880`'s *third backend*.
- `needed_for_self_hosting`: **no**. The compiler reached its fixpoint through C
  alone, and a second backend was never on §1.0's closure list.
- `argument`: The spec refuses only a path without clang at the boundary
  (`:412`, `:413`, `:449`). QBE by name is design.md's refusal, and it is
  architecture: every departure from Part 7 so far was a form, and a Part 6 row
  would become, through CLAUDE.md § 13, a where-not-to-go reaching row 91's
  cproc. §3.2 is its home, but the home carries no burden; the rule does.
  design.md has applied panel 039's standard outside Part 6 three times, in
  Parts 1 and 4, so §3.2's bullet carries its falsifier. And the falsifier is the
  author's own rank 3 made findable, which weakens no *never*. §1.11 point 1
  must be withdrawn with it, or design.md asserts a claim it has refused to
  test.
- `prediction`: (a) the commit applying this sitting's resolution changes
  `spec/heroes-spec.md` by zero bytes: `git diff --stat <base> <commit> --
  spec/heroes-spec.md` prints nothing, and `heroes measure` reads `real 14517`
  with digest `1a478758226c55a1`. Scored at the landing commit. (b) No issue
  meeting section 3's falsifier is filed before the `v1.0.0` tag. Scored then,
  by `issues.hero -- open` and the closed list, searching for this sitting's
  number.
- `condition`: my veto lifts the moment the refusal's text carries a falsifier
  of section 3's kind. I would move from approve to object if the sitting keeps
  §1.11 point 1's claim on the verifier or on an interpreter not yet built, or
  writes the refusal as a Part 6 row naming QBE without first ruling on row 91's
  cproc candidate.
