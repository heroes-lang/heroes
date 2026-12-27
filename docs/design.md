# Design Brief: **Heroes** — A Small Compiled Language Built for LLM Code Generation

**Read this whole document before writing any code.** It is not a feature list — it is a record of
*why* each decision was made. Many choices look arbitrary in isolation and are not. When you
disagree with something, check the rationale section for that item first; if the rationale doesn't
cover your objection, raise it explicitly rather than silently doing something else.

## The name

The language is called **Heroes**. Compiler binary: `heroes`. File extension: `.hero`.

It is an homage to David Bowie's *"Heroes"* (1977) — note that Bowie titled the album with
quotation marks around the word, to undercut it with irony. The author is writing a book about
programming languages with Bowie as a travelling companion, and this language is the book's running
example.

Two practical notes for the implementation:

- **Write it `Heroes` in prose, `heroes` for the binary and any identifier.** Don't try to carry the
  quotation marks into filenames, package names or the CLI — they will break shells and tooling. The
  irony lives in the prose, not in the paths.
- **Bowie references belong in prose, never in the language surface.** Section headings in example
  files, chapter epigraphs, the README, the book — all fair game. But keyword names, error message
  text, and library function names stay plain and literal, because they are read by a machine that
  has to parse them and by a model that has to learn them from a spec of about ten thousand tokens. A cute error
  message costs spec tokens and comprehension; a cute README costs nothing. This is the same
  discipline as Part 1.10 (ASCII-only syntax): personality in the packaging, precision in the
  substrate. The library as a whole may carry a name of the prose's register while what is inside it
  stays plain: Rebel, the library this project writes, is `rebel` in a catalogue, and its packages
  are `os`, `net`, `http` (M-rebel-library's decision 1).

One thing worth checking before committing publicly: whether "Heroes" collides with an existing
language, package registry entry, or trademark in this space. The name is unusual for a programming
language, which is a point in its favour, but a five-minute search is cheap insurance.

---

## Part 0 — Who this is for and what success looks like

### The author

One person, learning. Not a compiler expert. On macOS (Apple Silicon). The implementation will be
written largely with your help, which means the author's learning comes from *retrieval, testing,
and debugging* rather than from typing — and it runs **on the author's clock, never as a gate on
the work** (protocol inverted 2026-08-03, author instruction; the executable form lives in the
`/step`, `/decide` and `/learn` skills — **`/debrief` was split into the last two on 2026-08-12 and
deleted, and this sentence went on naming it for a fortnight**). Three consequences that should
shape how you work:

1. **Implement first; queue the understanding.** The assistant never stops mid-step to ask.
   Everything worth understanding — a new concept, a surprising output, a design default — becomes
   an entry in `docs/learn/`, read in `/learn` sessions **when the author asks and never
   otherwise**. Retrieval still comes first: the question before the explanation, because the
   gap between the author's guess and reality is the lesson.
2. **The assistant writes the tests; the author ratifies them.** Golden tests (a directory of
   `.hero` files each paired with expected output) remain the single most important artifact of
   this project. Each milestone's five adversarial cases stay marked
   `# UNVERIFIED — pending debrief` until the author has said what each one guards against.
3. **When something breaks, fix it and keep the symptom.** The raw symptom and the fixing commit
   are queued so the author can hypothesise before reading the fix — diagnosis is still where the
   density of learning is highest; it just no longer blocks the pipeline.

Also record every decision as a `decision` issue on GitHub, with its reason. In three months
this is the only thing that distinguishes reasoning from improvisation.

A declared end-goal of the journey itself: a **mini-book about how this language came to be** — the
adventure, the decisions, the prompts, the wrong turns. The journal, the decision issues, the panel
records and the story beats in `docs/records/book/` are its raw material, collected as we go; see
`docs/records/book/README.md`.

### Two definitions of success

**Near-term (the project is real):** a program that lexes, parses, type-checks, and emits C that
compiles and runs, for a subset of the language, on macOS ARM64.

**Long-term (the language is real):** the language can express its own compiler. A compiler needs a
tree with heterogeneous nodes, symbol tables, lists, recursive functions, error handling, and
multiple files. If the language can write that, it is not a toy. Historical precedent:
**Pascal-P4**, Wirth's self-hosting Pascal compiler, is roughly 4,000 lines of Pascal — published as
a book because it could be read end to end. That is the target scale.

The acceptance test for self-hosting is the classic bootstrap **fixpoint**: the Rust bootstrap
compiler builds compiler A from the Heroes source; A compiles the same source to `B.c`; B compiles
it again to `C.c`; `B.c` and `C.c` must be byte-identical. (Generated C, not Mach-O binaries —
binary identity additionally depends on clang/ld noise such as `LC_UUID` and DWARF paths.) At the
fixpoint the bootstrap compiler is archived and never maintained again: the final picture is
Heroes → C → native binary, with no third language anywhere.

### The measurable thesis

This language has one novel claim, and it is empirical, not aesthetic:

> A language designed so that *every plausible LLM mistake is a compile error* will produce working
> programs in fewer total tokens than a conventional language, even if its per-program token count
> is higher.

The number that tests this: **give the spec to an LLM, ask for ten programs, count how many pass the
type checker on the first try.** Then change one thing and re-measure. Nothing in this document is
proven. It is all argument. Build the measurement harness early.

A second, more diagnostic metric: take ten correct programs, inject one plausible error into each
(swapped same-typed arguments, missing variant case, forgotten `@`, mutation of an undeclared name,
typo'd identifier), and count how many produce a **compile error** rather than a silently different
program. Every design decision below was chosen to raise this percentage.

---

## Part 1 — Design philosophy

These are the principles. They are load-bearing. Every concrete rule in Part 4 is derived from them,
and if you need to make a decision this document doesn't cover, derive it from these rather than from
what other languages do.

### 1.0 Principle zero: the smallest self-consistent surface

> **Every syntactic form is a place where a bug can hide. The language is finished for v1 when it
> can compile itself.**

Self-hosting is **necessary, not sufficient**, as a criterion for a form to enter v1 — the stricter
version ("reject anything the compiler doesn't need") would delete the thesis features themselves
(`???`, the same-typed-argument rule, rich errors), which no compiler needs and this language exists
for. The burden of proof for any proposed form:

- it is on the **closure list** below (the compiler needs it), **or**
- it **provably serves the thesis** — a measured effect on the Part 11 metrics, or an argument
  derived from Part 1 that the panel accepts.

Neither → it waits, regardless of elegance. This gives the design a **stopping rule**, which
language designs normally lack, and it makes Part 7's ordering non-negotiable until the closure
list compiles itself. Ratified by panel 005 (2026-08-03) — with the historian's honesty clause on
record: no verified language ever used self-hosting as a feature freeze; this is a deliberate
departure. The closure-list audit runs at the M-generics-library checkpoint, under three riders: it is mechanical
(grep of the appendix plus a representative compiler pass, not opinion), it audits **spec
coverage** and arrives with named cuts (modules, file I/O, `args()`, `exit` are on this list but
not yet in the spec — mortgaged budget), and it assigns `file I/O`/`args()`/`exit(code)` a
runtime tier (§4.20 Tier 1 vs plain externs).

**The closure list** (what writing this compiler in Heroes requires): `record` · `variant` +
exhaustive `match` · `[T]` · `{K: V}` (order unspecified, panel 026) · `str` · `i64` ·
`bool` · `()` · `T?` with `?`/`.must()`/`.default()` · `=`/`@` bindings · `@` parameters ·
`if`/`else if`/`else` · `while cond` / `for x in xs` (including over maps) / `break`/`continue` ·
`return` · UFCS · function values · generics on functions · `test`+`assert` · file I/O · `args()` ·
`exit(code)` · modules · **spawning a process** (author instruction 2026-08-12: *the self-hosted
compiler must be complete*). The last row is the one the audit could not find: measurement 003 is
mechanical, so it audits what is *on* this list and structurally cannot see what is absent from it.
After the archive `heroes build` and `heroes run` are Heroes programs and they invoke clang, and
`int64_t system(const char *)` is `conflicting types for 'system'` — panel 030 R3's wall on a row
nobody had counted (panel 036). M-selfhost-probe prices it; the shape is a `hero_spawn` in
`hero_os.h`, beside the file and argument rows it already carries.

**A second absent row, found the same way and closed on the spot** (2026-08-12,
panel 039's verification; author decision in `/decide`): **the mangler's typehash**.
`h_library_map_<typehash>` reaches the generated C of any program that uses a
generic, and the fixpoint compares that C byte for byte, so the port must compute
the identical number — which `heroes/src/emit/mangle.rs` in the Rust bootstrap at `m-bootstrap-archive` said in a comment while being FNV-1a,
whose every ingredient is inexpressible in Heroes: an unsigned offset basis
(`int_out_of_range`, because `i64` is signed), a wrapping multiply (`panic: integer
overflow`, because §4.3 makes overflow an abort), and `^` (`reserved_operator`).
The hash is now a polynomial modulo 2^31 − 1 whose intermediates fit an `i64` with
three orders of magnitude to spare, and
`tests/golden/run/premise-mangler-hash-in-heroes.hero` computes it in Heroes so the
premise has the test CLAUDE.md §11 asks for. **The lesson is the audit's, not the
hash's**: measurement 003 is mechanical over this list, so a requirement absent
from the list is invisible to it — twice now, and both times the missing row was
something the *compiler itself does* rather than something a Heroes program
contains. Library closure: `print`, `len`, `push`, `slice`, `chars`, `keys`, `sort`,
`join`/`Builder`, `to_i64`/`to_f64`/`to_str`, `panic`, plus `map`/`filter`/`fold`/`find`/`any`/
`all`/`range` written in Heroes.

One pattern deserves stating now because the whole self-hosted compiler will be written in it:
**error accumulation**. `T?` carries one error and `?` aborts the current computation, but a
resolver and a type checker must *collect* diagnostics. With no globals and no closures, the
compiler threads a mutable list through its passes: `@diags: [Diagnostic]`. This is ordinary
Heroes — but the spec shows it as an idiom, and the golden tests pin it.

### 1.1 The triangle, and its hierarchy

Three forces, and they are **not equal**:

- **Implementation simplicity is a constraint, not a goal.** It sets the ceiling. If we exceed it the
  compiler never gets finished and there is no project. It is non-negotiable but it is not the thing
  being maximised.
- **LLM comprehension is the objective.** Operationally this means one thing: the percentage of
  programs that compile on the first attempt.
- **Token economy is an indicator, and frequently a misleading one.**

Operational hierarchy: simplicity sets the ceiling, comprehension decides, tokens break ties. When
tokens and comprehension conflict, **tokens win only when comprehension is indifferent**. And above
tokens there is now a fourth force: **§1.12's robustness**, which decides between two admissible
forms when one of them can be made to crash.

### 1.2 The cost formula

```
real cost = program tokens × (1 + rewrite rate)
```

The two factors differ by orders of magnitude. A clever compact construct might save 5% of a file's
tokens. A single correction round-trip — model receives error, re-reads a file, rewrites a function,
recompiles — costs 500–2000 tokens. On a 3000-token program, **one correction round wipes out ten
syntactic optimisations**.

Therefore: any construct that saves tokens but raises error probability is almost always a net loss,
even when the saving looks large and the risk looks small. This inverts the natural instinct.
The instinct says "shorten everything and be careful". The formula says **"eliminate errors and only
shorten when it's free"**.

### 1.3 Locality is the currency

An LLM reads *locally*. It has no project in its head, cannot jump to a definition, does not reliably
remember a file it read twenty messages ago. So:

> **A construct is good for an LLM if the meaning of a line can be determined from that line plus the
> signature of the enclosing function.**

Constructs that fail this test — and note that they are almost all *cheap in tokens* and *beloved by
humans*: inheritance, operator overloading, macros, global type inference, dynamic dispatch, implicit
conversions, ambient context (`with`, `using`, globals). The category to reject is not "verbose
constructs", it is **"constructs whose meaning lives elsewhere"**.

Fortunate side effect: non-local constructs are also the most expensive to implement. Maximising
locality satisfies comprehension *and* simplicity, and is roughly neutral on tokens. The triangle
mostly collapses to a point when viewed from here.

### 1.4 Redundancy is not waste

Natural language is redundant, which is why a typo leaves a sentence comprehensible. Verbose
languages act as a safety net: when an LLM makes a mistake in Java, it typically produces a
*compile error* rather than a silently different program.

In an extremely compact language every token is load-bearing, so one wrong token produces a program
that is **different but valid** — a silent bug. Real-world evidence: **K** and **APL** are genuinely
ultra-compact and in production use, and LLMs work poorly with them. Not for lack of training data
alone: each glyph carries too much, and getting one wrong yields the wrong answer rather than an
error.

So redundancy is spent deliberately, where errors actually occur, and nowhere else.

### 1.5 The declaration/use asymmetry

A construct appears in two kinds of place:

- **Declaration sites**: one per entity.
- **Use sites**: many — ten, a hundred.

Tokens are paid mostly at use sites. Comprehension is gained mostly at declaration sites, because
that's where the contract lives. **The two needs are in different places, not in conflict.** Rule:

> **Verbose where you declare. Terse where you use.**

Full signatures, explicit types, documentation at the declaration — paid once. No redundant
annotations at use sites; anything derivable is derived. Note this is the *opposite* of many
"expressive" languages, where declarations are short and use sites carry annotations.

### 1.6 The spec budget

**The entire language specification — syntax, semantics, built-in library — must fit in 16384
tokens, measured by `claude-opus-5` through `POST /v1/messages/count_tokens`.** The document
stood at 10,048 the day this number was set.
That document is not documentation, it is *the prompt*, so the tokeniser that counts it must be the
one that reads it — a sentence this section did not contain until 2026-09-09, and its absence cost
998 tokens (`docs/measurements/023-the-instrument-was-not-the-readers.md`).

This is the forcing function that makes the whole project coherent, because it merges two goals into
one: every feature has to pay rent in spec tokens, and a language whose spec fits in a few pages is
necessarily a language one person can implement. Want generics? That's ~200 tokens of spec — justify
it. Want three ways to write a loop? Triple cost, zero gain.

**MEASURED, 2026-08-04 (panel 011): spec v0 is 1989 tokens (Anthropic legacy) / 2048 (cl100k) /
2050 (o200k).** The word heuristic every earlier verdict relied on said 1496 — low by a third. So
the 1500 budget was breached on the day it was written and nobody could see it, and the 2000
ceiling that replaced it was already breached on the pessimistic bound the hour it was set.

**Raised to 3000 by author decision (2026-08-04; panel 012, retro-record) — the first budget number
in this project's history set against a measurement rather than a guess.** It left ~950 tokens of
headroom on the binding instrument, which was taken to be roughly what §1.0's mortgaged closure items
(modules, file I/O, `args()`, `exit`) plus the deferred sentences would cost. **Raised again to 4096
by author decision (2026-08-10; panel 024, retro-record.)** **Raised again to 6144 by author
decision 2026-09-09**, and this time **the number carries its instrument**, because the last one did
not. It is `claude-opus-5`'s count through `POST /v1/messages/count_tokens`, content less that
model's own measured request offset, and the spec read **5094** on the day it was set. **Raised again to 10240 by author decision 2026-09-14**, taken while
M-marked-acquisition was landing `acquires <releaser>` and the document stood at **7921** real
against 8192 — **211 free** once §4.19's FFI floor is deducted, which is two forms' room and not
three. The instrument is unchanged and **the raise relaxes nothing**: the payment rule below is
unconditional at every level, so every row of `docs/measurements/010` is owed exactly as before.
It is **10 × 1024 and not 10000**, because the site derives this number rather than restating it
and says it in K — `site/src/lib/claims.ts`'s `ceilingK` refuses a ceiling that is not a whole
number of them, which is what keeps one number in one home. **Raised again to 16384 by author
decision 2026-10-14**, the day the chain was re-ordered consolidation first, with the document at
10,048 real and 132 free after the FFI floor: the author's reading was that the number had served
as a discipline and as a sentence for the site, and that no measurement ties ten thousand tokens to
a model's reading. **Two rules come with it, and they are what make it a thermostat rather than a
thermometer** (panel 024's warden, below): the rows from M-buildable-structs to
M-compatibility-promise, the consolidation block, spend at most **1,500** real tokens before the
thesis harness has run, and an addition past them waits for it; and the next raise rests on what
that harness measures a token of specification to buy, never on the document having approached the
ceiling: **the ablation the harness makes is of the productions** (the spec without its grammar
rules as one of Part 11's variant contexts, panel 133's prediction 3; panel 226 amended this
sentence on 2026-10-20, which until then promised *an ablation by section* that no run makes). It is **16 × 1024**, for the site's reason above. **Raised
before that to 8192 by author decision 2026-09-12**, to make room inside this document for the grammar's
productions (panel 133, which found that every free-standing grammar in the survey has been
archived and that the one arrangement still alive is Wirth's, the productions beside the prose they
govern). The instrument does not change, and **the raise relaxes nothing below it**: the payment
rule is unconditional at every level, so each block of productions owes a named removal or a
registered prediction exactly as a sentence does.

**What the 4096 was, and why it was never the reader's number.** It was the maximum over the two
VENDORED instruments, and the larger of those is `cl100k_base`, which is **OpenAI's**. Measured
2026-09-09: the spec was 5094 real against a stated 4096, so the document had been **998 over** a
ceiling it was told it was 40 under, and it was over on the older Claude generation too, at 4127.
The sentence this paragraph used to carry — *the reader's real tokeniser is unpublished, so the ~2%
spread applies to the ceiling* — was right to worry and an order of magnitude short: the gap between
two live Claude generations is **967**, against a vendored spread of 78. **One pinned model id binds
and moves only by author decision** (panel 123 R3); the spread over other ids is published beside it
and gates nothing, because Opus 4.7 counts the same content as Opus 5 and wraps it differently, so a
maximum over a SET is not a property of the document. The offline vendored count stays as what it
always correctly was: the detector that answers *did the spec move and nobody say so*.

**The soft line was 2000, and it is RETIRED as of 2026-09-09** — panel 123 R7, and it is the named
removal that pays for the raise above. It was never rescaled with the ceiling, deliberately, and
panel 024's warden gave the reason in a line that still holds: *a soft line that moves whenever the
document approaches it is a thermometer, not a thermostat.* What retires it is not that argument but
a measurement: it was set when the spec read 2231 on the vendored instrument, and on the real one the
spec has been above 2000 since v0 — about 2600 real against 1989 vendored — so it was **never once
slack** and the branch below it was unreachable in practice. **What replaces it is stricter, not
looser: the payment rule is unconditional.** Every amendment owes a named removal or a registered
prediction naming an instrument that exists today (panel 012, as amended by panel 046), at every
level, with no threshold to be under.

**The two payments are held to the same standard, which they were not** (panel 046, ratified by the
author 2026-08-13). A **named removal** is measured in the commit that spends it. A
**registered prediction** is admissible *as payment* only if it names (i) the instrument that will
score it and (ii) the milestone at which it is scored — **and that instrument exists on the day of
registration**: metric 3, `heroes mutate`, `heroes measure`, a line count, a compile, a diagnostic
transcript. A prediction naming an instrument nobody has built is still **registered as an
observation**; it simply pays nothing. The rule is not a new burden, it is what the record already
shows: **every prediction this project has scored named an instrument that existed when it was
written**, and of the six ledger rows bought with a prediction, none has ever been collected —
because each named metric 2, which the author scheduled at M-selfhost-fixpoint. This is CLAUDE.md
§12's rule applied to the other branch: a refusal is held to the same standard as a feature, and so
is a promise.

**An outstanding prediction is re-decided, never renewed.** At the milestone it names it is scored,
or it is marked `lapsed` in the ledger row that spent it and the clause it bought is re-argued on
its merits under the removal branch. Nothing is deleted from the record. The shape is Java's JEP 12
— a release boundary that invalidates the artifact and demands a new one — and not a clock, because
a clock with a free reset is the one mechanism the record shows failing: IETF Internet-Drafts expire
at six months and are re-posted unchanged (the draft to abolish expiry expired), sunset clauses are
renewed by the inertia they were meant to overcome, and FDAAA 801's 12-month deadline ran fourteen
years to its first notice, has never produced a fine, and sits at 41% compliance. This project has
already run the clock version and lost: `docs/work/SCHEDULED.md (retired 2026-09-12)`'s panel-036 item says *"Score at
M-ffi-ladder close"* and was still open after that milestone closed.

**What the raise is not backed by, recorded rather than argued away** (panel 024). The mortgage above
justifies about 3181 (2231 + 950), which clears 3000 by 181 and is a precise reason to raise. 4096
leaves **915 tokens with no named claimant — 41% of the current spec** — and the mortgage figure was
itself derived *from* the old headroom (3000 − 2048 = 952) rather than costed per item. Measured over
the document's first week: seven amendments, **+183 tokens total (+8.9%)**, **zero removals**, while
the ceiling moved +173%. The warden's summary is the fairest reading available: the number tracks
neither the document nor a costed need, and 4096 is the shape of a context window rather than of a
language.

**So the veto moves and something has to replace it.** The mean per-amendment delta is not quoted
here, because a number copied out of the ledger expires silently and this sentence has already done
it once: it read *"the observed mean of +30 tokens per amendment, so 4096 binds after ~61 more
amendments — a threshold that fires after five dozen panels is not an instrument"*, and the live
mean is **roughly twice that** (panel 046, measured from the ledger). The ceiling is therefore about
twenty amendments away rather than sixty, and the argument this paragraph makes is weaker than it
was written to be. The live figures are two artifacts rather than one, and the split is
panel 086's (2026-08-19, at the archive): the **history** is `docs/measurements/010-spec-budget-ledger.md`,
one row per amendment with what it cost and what paid for it, moved verbatim out of the bootstrap
before `crates/` was archived on 2026-08-19; the **figure** is `SPEC_TOKENS` in `tests/harness/suite_spec.hero`,
which `heroes measure` re-derives and compares on every run, and which now also checks the ledger's
newest row and its row count against itself. Read the history there and trust the figure here. Two checks are owed, both enforceable at
2231 rather than at the ceiling, and both are queued rather than adopted here because they are
architecture (CLAUDE.md §4): a **delta gate**, failing when a commit's spec delta exceeds ~+50 tokens
without a named removal or a registered prediction — level-independent, so it survives the next
raise — and a **mortgage ledger** quoting each closure item separately, so that 2231 + Σquotes
clearing the ceiling is arithmetic somebody can read.

**Why 1500 fell.** (Raised to 2000 on 2026-08-04, panel 009; superseded the same day by the measurement above.) Two reasons
are on the record. First, 1500 was a forcing function, never a measurement — and it was being
defended with a 1.33 tokens/word prose heuristic applied to a document that is ~14% punctuation by
character, so the figures every budget verdict rested on (~1496) may always have been ~350 low
(panel 008). Second, this document has instructed from the start that the count be taken *with a
real tokeniser, not by estimation* (Part 10); until `heroes measure` does so, the spec's true size
is unknown and no headroom claim means anything.

Note what this leaves unaudited: §1.2's cost formula has two factors, and only the first is now
measured. The rewrite rate needs a model in the loop, so until metric 2 runs the formula remains
the design rule it always was and stops being an audited one (panel 011). Metric 2 first ran on
2026-10-24 (measurement 052): the rewrite rate read 0.198 on Sonnet 5.5 strict and 0.147 control,
the round-trip's median 3,619 tokens (a correction turn's uncached input and its output, thinking
included, by the run's own usage); the formula is audited from that day (panel 226's R12).

**The discipline the number was proxying for survives independently of headroom: every addition
still carries §1.0's burden of proof — compiler-need or a measured thesis effect — and a bigger
budget buys no exemption from it.** A spec that grows to fill the budget because it can has failed
§1.2 just as surely as one that breaches it. Honest counter-evidence on the mechanism, and it has
already moved once: over the document's first seven amendments the named-removal clause produced
**zero** removals (2026-08-04, panel 024) — and that sentence stood here, unqualified, long after it
stopped being true. It subtracts now, in a minority of sittings; the branch that has produced
**nothing** is the registered prediction, which is what panel 046 repaired. No count is restated in
this paragraph on purpose: `docs/measurements/010-spec-budget-ledger.md` carries them, it moves in
the same commit as the spec, and a figure that lives in one place cannot die in another. **Panel 086
narrowed that last clause rather than repealing it** (2026-08-19): its subject is *this paragraph* —
undated, unchecked prose — so the rule it states is that **a number may live in a second place only
if it is checked or dated**. A ledger row is dated. `SPEC_TOKENS` in
`tests/harness/suite_spec.hero` is checked, three ways, by the harness the archive left standing.
Prose is neither, which is why none appears here.

Historical calibration: Wirth's **Oberon report** is sixteen pages, and an entire operating system
was written in Oberon. That is the right order of magnitude for one person.

**The spec has a budget; the compiler does not, and that is now a decision rather than a gap**
(author 2026-08-12, taken in `/decide`; recorded by panel 020's compiler-engineer as an open
question). Measured the same day: `archive/bootstrap-rs/heroes/src` (named `crates/heroes/src` until 2026-08-19) is **25,482 non-test lines**, 27,399 across
both crates — against Pascal-P4's ~4,000 — and 21 files are over CLAUDE.md §11's ~300. A global
ceiling was considered and refused, for a reason worth stating so nobody re-derives it as an
oversight: the bootstrap compiler is **scaffolding with an expiry date** (CLAUDE.md §10's declared
exception, M-selfhost-fixpoint), and a number that constrained it would constrain the artifact the
project is about to archive. What "does it fit one person" measures is the **Heroes** compiler, and
that number does not exist yet — M-selfhost-probe is what produces its first estimate. Until then
the only live ceiling is the per-file one, which is enforced per file, is read every time somebody
opens a file, and has caught two real breaches this way.

### 1.7 Core plus elaboration

A well-designed language is not a set of features. It is a **tiny core** plus a set of
transformations that reduce everything else to that core. The theory calls this a *core calculus*
plus *elaboration*; it is how ML, Haskell and Scheme are formally described.

This is not academic elegance — **it determines the size of your compiler.** Anything in the core
must be implemented in the type checker *and* the lowering *and* the backend. Anything that is sugar
is erased by one function **on the way into the IR** and never touched again (panel 019: the erasure
happens *inside* lowering, not in a pass before it — there is no desugared tree, and `--dump-ir` is
the evidence that the table below was honoured).

**Therefore the working criterion for "is this a simplification?": does it move something from the
core to the sugar, or remove a special case from the compiler?** Not: does it shorten the syntax.

The core is **seven constructs** (Part 5). Everything else — `if`, `for x in xs`, `?`, `T?`, UFCS,
`test`, `assert` — is sugar.

### 1.8 Compare against the real alternative

The most common design error is comparing a feature against *nothing*. Always compare against what
you'd actually write without it. Worked example — generics look expensive at use sites (`<>`, type
arguments), but the alternatives are:

- **Duplicate the code** (`StackInt`, `StackString`) — hundreds of tokens per copy, far worse.
- **Use a dynamic `any`** — cheap in tokens, but converts compile errors into runtime errors, which
  the cost formula forbids.

So generics *pay for themselves* on tokens. The naive intuition was wrong because it compared
against the void.

### 1.9 Semantics familiar, surface original

An earlier version of this design used "familiarity is free tokens" as a tie-breaker on every
surface choice. Applied thirty times in a row, that criterion inevitably produces a clone of an
existing language — and taken to its conclusion it says "just use Rust and write nothing".

The distinction that was missing:

> **An LLM struggles with unfamiliar *semantics*, not unfamiliar *spelling*.**

Tell it that `@` declares a mutable binding and it learns that in one line of spec and never gets it
wrong. Give it an ownership system with lifetimes and it gets it wrong forever. The tokeniser, for
its part, has no preference between `fn` and `::`.

So: **familiar semantics, original surface.** The transfer that matters is conceptual — functions,
records, `match`, errors-as-values — and that is retained regardless of spelling.

### 1.10 Syntax is ASCII-only

Language symbols are ASCII. Strings and comments are full UTF-8. Rationale: non-ASCII glyphs
tokenise badly (2–3 tokens instead of 1), can't be typed on some layouts, and break under
encoding-mangling tools. This is Go's, Rust's and Zig's choice. Related: this is why `§` was
considered and rejected as a symbol.

---

### 1.11 The founding constraint: Heroes imposes no standard library

**This is where the project started, chronologically and logically. It is a hard requirement, not a
convenience.** The original brief was: *a simple compiled language with modern syntax that can use
other languages' libraries, so I don't have to write a standard library.*

Every architectural decision downstream serves this. Restating it as a rule:

> **Heroes ships a minimal runtime and nothing else, and imposes no standard library. Anything a
> real program needs beyond that runtime — maths beyond arithmetic, files, sockets, regex, JSON,
> crypto, compression, databases, HTTP — comes from a package the program carries or from a C
> library through the FFI, and the FFI is every package's door to the platform. Rebel, the broad
> library this project writes, is such a package: a program takes it or leaves it, nothing of it
> is compiled into the compiler or the runtime, and the compiler is not written with it. There is
> no standard library to obey; there is a Rebel to call, or not.**

This is not laziness, it is the leverage that makes a one-person language viable: a modern standard
library is more work than a compiler, so the language is whole without one, and a library is work a
program may take on or leave. Rebel is written beside the language, not inside it. The compiler takes
none of it; what Rebel needs of the platform beyond the runtime's own doors is the platform layer, C
of this project's own archived beside the runtime, whose archive stands on the link line of a
program only where a module it compiles holds a group saying `layer` (spec § 13; panel 260,
provisional, author ratification pending), and whose members the linker takes into such a program
only where a module it reaches binds them, measured, never only where the program calls them
(`compiler/cli/layer.hero`, `compiler/cli/layer_reach.hero`). A program none of whose groups says
it asks the layer nothing and links none of it, and there is no fallback: a group that binds the
layer without the word is refused, where it is defined. A member of the layer that does not compile
where a program is built is left out of that build alone, nothing of its refusal kept, and stops only
a build whose link needs it, told the member, where clang stopped and at which level, as the
machine's (panel 272's R1, R3 and R6, ratified by the author's reading of 2026-12-11, amending panel
260's R5 and narrowing panel 266's R2).

**Three levels of interoperability exist, and Heroes deliberately targets only the first:**

1. **The C ABI.** C, C++ with `extern "C"`, exported Rust/Zig/Go, Swift `@_cdecl`. **One FFI
   mechanism opens all of it.** This is the broadest and cheapest level, and it is the one we take.
2. **Managed runtimes (JVM, .NET).** Here an FFI is not enough — you have to *run on* that runtime,
   or you pay marshalling on every call. Enormous library access (NuGet, Maven), but you inherit
   that runtime's object model and your language's semantics bend to it. Rejected: it would mean
   emitting CIL or JVM bytecode and inheriting a GC, which contradicts both the memory model and the
   native-binary goal.
3. **Interpreters (Python, Node).** Requires embedding the interpreter. This is Mojo's route to
   numpy/torch. Rejected: the boxing it implies would make every C call require unbox-in/box-out,
   which is precisely the glue we refused to write.

**The accepted cost of choosing level 1:** no access to C++ templates or the STL, and no access to
anything that only exists inside a managed ecosystem. A modern C++ library is reachable only through
a C API it ships itself, and one with none is out of reach (§4.19, panel 268; until 2026-12-07 this
said *only through a C shim you write yourself*). This is a real limitation and it is accepted.

**What "minimal runtime" means, concretely.** Two tiers:

*Tier 1 — the C runtime* (must be C; the language cannot express it): allocator, `incref`/`decref`,
the `str` representation with concatenation and slicing, the array with `push` and bounds checking,
the hash map, copy-on-write checks, `panic`, `print`, numeric conversions, `join`. A few hundred
lines. See 4.20.

*Tier 2 — written in Heroes itself*: `map`, `filter`, `fold`, `find`, `any`, `all`, `range`, the
`T?` helpers, and — since panel 036 — **the program's edges**: `read_file`, `write_file`, `args`,
`args_checked` and `exit`, with `validated`, which copies a C string back as a `str?`, written over
`extern`s against a `hero_os.h` this project ships (corrected 2026-11-06, panel 234's R11). This is
the payoff from
generics (4.12) — these are library code with `test` blocks, not compiler magic.

**Why the edges are Tier 2 and not built-ins**, which is the decision panel 036 spent its session
on. §1.7's test is mechanical, and `read_file -> str?` fails it: a `T?` is a per-translation-unit
generated struct named by index, so the C runtime has no name for one and cannot return it — the
built-in route needs a second composition arm in the emitter and an ABI bump, and the Tier-2 route
needs zero backend lines. The precedent runs the same way and is unusually clean: **Pascal
predeclared file I/O, command-line access and termination; Kernighan's 1981 paper itemises all
three as defects; Oberon predefines none of them.** Nim, whose surface this project copies, reaches
the same ergonomics from an auto-imported module rather than from the compiler, and Odin could
redesign `core:os` in 2025 *because it was a package*. `exit(code)` is Tier 2 as
well: the `_Noreturn` C's flow analysis needs, which C itself took 22 years and WG14 N1453 to admit,
is `hero_exit`'s, in `hero_os.h`, which the Heroes function calls once it has refused a code
outside 0 to 255 (task 2250; corrected 2026-11-06, panel 234's R11, the sentence having been false
since `0503df194`, 2026-08-12). **The spec names all five, and `validated`, with their signatures,
and says nothing about which tier they live in**, because that is not something a reader of a program
can observe.

**That is the whole of what the language provides.** Everything below is *not* provided by it: a
program binds a C library for it through the FFI, writes it in Heroes, or takes a package that does.
The third column names Rebel's package for the need where Rebel has one. Where each of Rebel's
packages stands on C is its rules page's to say (`rebel/examples/README.md` § A1, its column *C
under it*): over the system's own library, as `tls` stands over the platform's TLS; over a C library
the page names, as `sql/sqlite` stands over SQLite's; and elsewhere in Heroes, what reads data from
outside among it (M-rebel-library's decision 24, which admits a vendored C library for cryptographic
primitives, since they read no outside data: the author's answer of 2026-11-19, decision 2594).
**That rule is Rebel's, for Rebel's own packages, and binds no program**: a program binding cJSON,
PCRE2 or zlib itself stands at §4.19's own fence, as first-class as any binding.

| Need | A C library a program binds | Rebel's package |
|---|---|---|
| `sqrt`, `sin`, `pow`, floating-point maths | `libm` | `math`, over `math.h` |
| File and directory operations beyond `read_file`/`write_file` | `libc` | `fs`, `path`, `os` |
| Time, dates, clocks | `libc` | `time` |
| Random numbers | `libc` | `random` |
| Sockets, DNS, TLS | `libc`, OpenSSL | `net`, `dns`, `tls` over the system's own TLS |
| HTTP | libcurl | `http` |
| Regular expressions | PCRE2 | `regex` |
| JSON | cJSON, or write it in Heroes (a JSON value is literally a `variant` with payload — a good fit) | `json` |
| Hashing, crypto | OpenSSL, libsodium | `hash`, `crypto` |
| Compression | zlib | `compress` |
| SQL | SQLite | `sql/sqlite`, over SQLite's library |
| Terminal UI, graphics, audio | ncurses, raylib, SDL | `term` and `tui` for the terminal, `image` for images in memory; none for a window or for sound |

**A package does not change this: it is code a program carries.** A program takes one by an entry of
its own catalogue (spec § 1): `heroes add` places it in the program's `heroes.packages/`, a folder no
`use` can spell, from the index the catalogue names, and the program reaches it as
`use <rebel>/strings`. A package is written in Heroes alone where Heroes can say it, and over a C
library through a binding it carries where it cannot; it is verified by the checker, by its own
`test` blocks and, over C, by clang against the header it names, as a program's own binding is.
Nothing a program reaches without an entry of its own catalogue is a package's code, and no
package's source reaches `compiler/library_source.hero` (panel 097's condition 5; panel 234's B5
veto). The compiler checks every placed tree's fingerprint with the runtime's SHA-384 and SHA3-384
doors and never with a package's code, so no package verifies itself (panel 274's R1; until
2026-12-22 this said *with the runtime's SHA-256 door*). And no package ships platform C of its own (panel 234's
own words; until 2026-12-07 this said *C of its own*, which that sitting's R8 contradicts, giving a package
a `static inline` rename in a header of its own): a door in such a header is compiled into the units that read
it as a program's door is, the package's unit taking its own search path and the program's words (§4.19,
panel 268), and what a package needs of the platform is the runtime's `hero_os.h`, the platform layer archived beside the
runtime (panel 234's R6, feature 2295), or a C library it binds by an `extern` group, as Rebel's
`sql/sqlite` binds SQLite's. Where a member of the layer opens a library at run time, OpenSSL's on
Linux among them, it types that library's functions by hand, one list per member, and the net's `runtime`
suite holds each list to the library's own header on every Linux leg (panel 266's R1, task 2593; until
2026-12-22 this said *and no header checks them*).
So the language still ships its runtime and nothing a program could carry instead.

**The compiler is written with no library.** It takes nothing of Rebel (M-rebel-library's decision 6)
and holds no catalogue of its own, **with no exception**: the one that decision foresaw, the package
manager written with Rebel on its own row, M-rebel-packages-manager, was withdrawn by the author's
decision of 2026-12-08, meant as *bringing Rebel into the compiler would spare us external
dependencies, but would break the no-standard-library promise for good*, and the row retired into
M-delivered-toolchain (`.claude/rules/rebel.md`); `heroes add` and `heroes fetch` are verbs of the
compiler, so they take no library either. Until 2026-12-21 this paragraph named that exception (panel
270's R7). Panel 242's ruler stays, as the rule for any package the compiler would take: taken only
where the compiler's own tree, every line of every placed file counted, is smaller after the step than
before, or a copy the step deletes is measured crashing or answering wrong, the step deleting every
live copy of that package's contract in the compiler (panel 242's R1 to R4, ratified 2026-11-10; the
unit, every placed file, is panel 250's R2, ratified 2026-11-15).

**How the two verbs reach the network is panel 270's R1 and R2** (ratified by the author's reading of
2026-12-10, decision 3218): they speak HTTPS themselves, an HTTP/1.1 client written in Heroes under
`compiler/fetch/` over the runtime's TLS member of the platform layer, and read a `file://` address
in-house, trusting the system's store of roots or `SSL_CERT_FILE`'s file alone and carrying none; and
`git`, where a `git = ...` entry still needs it, runs once, a consumer of an index needing none. **R1
supersedes panel 235's R10 for `curl`** (*`git` and `curl` run as programs ... never a library bound
into `heroes`*), and panel 242's R5 keeps its refusal of libcurl, its reason *nothing else installed*
retired by the runtime's TLS member, which entered on 2026-11-17; both sittings are records and are
not rewritten. R2 landed on 2026-12-15 (feature 3222) and R1 on 2026-12-21 (feature 3227): since
then neither verb starts `curl`, and `heroes doctor` asks for `git` alone (task 3231); until then
`heroes add` and `heroes fetch` launched `curl` as panel 235's R10 had them
(`compiler/fetch/transport.hero`).

**A git entry says who asked for it, and only a person's word offers an account** (2026-12-25,
panel 277's question (f), ratified by the author that day). `git` answers a host that asks for an account with
the one the user's machine keeps for it, which is right for an address the user wrote and wrong for
one a package's catalogue brought in. So `heroes add` ends such an entry with `needed_by =
"<entry>"`, the package that asked, and a host that only such entries name is offered none, by `add`
or by any later command. An entry without the key is a person's; `heroes add <address>`, or the line
taken out by hand, makes one so, and `add` says when it does. The key is refused on an entry that is
not git. Two routes not taken: a question at the terminal, which a build machine cannot answer; and
the mark kept in the placed folder, which a fresh clone does not hold. Its price: a `heroes` of 0.7.0
refuses a catalogue that holds the key, naming it.

**The consequence for design priorities: FFI ergonomics rank alongside comprehension, not below it.**
Every package that reaches the platform reaches it through the FFI: Rebel 0.1.0 declares 433 C
functions and 453 constants in 33 `extern` groups across 23 files, held to their headers exactly as a
program's are (an `awk` over its groups, 2026-11-20). When a choice makes bindings harder, that is a
serious cost, not a footnote. Several decisions
already recorded in this document exist for this reason and should not be revisited:

- **Indices from 0** — otherwise every boundary becomes a silent off-by-one (4.9).
- **Strings always NUL-terminated** (`len+1` allocated) so `.cstr()` is free with zero copies (4.20).
- **No exceptions** — unwinding across the C boundary is undefined behaviour (4.6).
- **Errors as values** — maps onto C return codes without machinery (4.6).
- **Refcounting rather than a tracing GC** — a tracing GC would need stack maps and safepoints, and
  would force pinning and finalisers around every pointer handed to C (see the memory model).
- **Native compilation rather than wasm** — wasm cannot call native C libraries at all (3.2).

**The tension this section used to carry is resolved.** An earlier revision chose QBE for its
learning value while admitting that "QBE makes the FFI harder than emitting C would" — no headers,
every signature transcribed by hand, macros and `inline` functions unreachable, nothing verifying
declarations against reality. Since FFI ease is a founding constraint and not a preference, the
backend is now **C emission** (§3.1; decided in panel 001), and the three points that managed the
tension become:

1. **No code generator but the C emitter reads the IR** (Part 6, *A code generator that reads this
   compiler's IR*; panel 265, 2026-12-03). Until that day this point read *The internal IR stays
   clean and backend-agnostic — a claim that is only redeemable by actually building a second
   backend, which is why the QBE backend is scheduled post-fixpoint (Part 7 item 14) rather than
   left as "maybe"*: the claim was decision 6's first reason for scheduling QBE (whose item is 15),
   and it was withdrawn with that backend, which the author refused. What is true of the IR,
   measured that day: no module of `compiler/ir/` has a `use` line naming one of `compiler/emit/`;
   the chain of `use` lines reaches four of them, `key_pointer`, `synth`, `synth_places` and
   `worklist`, every path through `checker`, which asks them for walks of a type and not for C
   (`python3 -I docs/panel/265-reports/critic-closure.py .`: 428 modules, 4 under `emit/`, and 0
   with `checker` cut); `compiler/ir/emissions.hero` keeps the rule *IR instructions, not C: the C
   backend is `compiler/emit/`*, and `compiler/ir/verify.hero` justifies one of its invariants by
   the C emitter's labels, so the IR's shape carries choices made for C that it does not state.
   What a compiled program means is checked against a second implementation of the language's
   semantics, `tests/harness/gen_eval.hero` (panel 231's R1), over the generator's subset, and
   against every run golden's `.expected`.
2. **A shim is a header of the program's own** (§4.19, panel 268, the author's answer *7d* of
   2026-12-07): `static inline` doors compiled into every unit that reads the header, for what no group
   binds, an argument past a `...` or a function-like or `_Generic` macro. Until 2026-12-07 this point
   said a thin `.c` shim was standard practice for C++ libraries and awkward struct-passing, compiled by a
   route §4.19 left undecided (and until 2026-12-03 *compiled by `heroes cc`*, which is no verb). `inline` functions and `#define` constants are now
   reachable directly, because clang compiles the C that reaches them, which is why Part 6 refuses
   a second code generator from the IR (panel 265), so shims are for the hard cases only. A
   function-like macro is not: it has no parameter types for clang to hold a declaration to, and it
   is reached through a `static inline` function in a header of the program's own that calls it,
   bound like any function and compiled with the program's own unit (panel 185 R1, 2026-10-02;
   until that day this point said macros were reachable directly).
3. **FFI signatures are verified by clang against the real header** (`importc`-style declarations,
   §4.19) — a wrong type in an `extern` is a *compile* error, which is this project's thesis applied
   to the boundary.

### 1.12 Robustness, and a boundary that is complete and defended

Stated by the author, 2026-08-14, and it belongs beside §1.11 because it is that constraint's
consequence rather than a separate wish. Everything a program reaches of the platform comes through
C, its own bindings' and its packages' alike, so the C boundary is where this language's guarantees
end — and a guarantee that ends quietly is not one.

> **A Heroes program must not segfault and must not corrupt memory.** That is a goal of the
> language, not a quality of its implementation. And the boundary is **complete**: any C library
> must be bindable, because a library Heroes cannot reach is C code the author has to keep writing
> by hand — which is §1.11 failing at the one thing it exists to do.

Three consequences, and the third is the one that costs something.

**It is a tie-break, and it outranks the triangle's lower two.** §1.1's hierarchy — simplicity sets
the ceiling, comprehension decides, tokens break ties — gains a rule above tokens: where two
admissible forms disagree and one of them can be made to crash, the other wins, whatever it costs in
tokens or in elegance. The operational statement lives in CLAUDE.md §12, which is where a rule that
decides between artifacts belongs; this is its argument.

**It does not suspend Principle 0.** §1.0 binds what *enters* the language, and "it would be safer"
is not an entry ticket any more than "it would be elegant" is. A form still enters because the
compiler needs it or because it serves the thesis. What §1.12 decides is the *shape* of a form
already admitted, and which of two admitted shapes wins.

**Defensive, and the cost is real.** The compiler and the runtime **check rather than assume**, and
they check at the boundary even where the value is known to be good — a `cstr` from `s.cstr()` can
never be null and is null-checked anyway, because the alternative is a rule that has to reason about
where a value came from, and provenance is a premise about the world (CLAUDE.md §11). That is one
predictable branch per FFI argument, and it is paid deliberately. The precedent is this document's
own: CLAUDE.md §7 already requires arithmetic to abort through `__builtin_*_overflow` rather than
reach C's undefined behaviour, and to guard `%` like `/`. §1.12 is that obligation stated as a
principle instead of as a backend rule, so the next boundary that needs one does not have to be
argued from scratch.

**What would make this wrong** (§12, panel 039's standard applied to a principle): a measured case
where a defensive check *hides* a defect rather than surfacing it — an abort that stops a program at
a place that tells the reader nothing, where the crash would have named the cause. Then the check is
in the wrong place, not unwanted.

## Part 2 — Non-goals

State these plainly so nobody drifts:

- **Performance is not a goal.** Not a secondary goal, not a tiebreaker. Where a choice trades speed
  for simplicity, take simplicity every time. (This is what licenses value semantics with
  copy-on-write, aborting on overflow, boxing in an array for recursive types, etc.)
- **No standard library is imposed: the language and its runtime stay minimal.** See 1.11 — this
  is the founding constraint, not a consequence. The language and its runtime accumulate no
  convenience functions, since every one added there is a permanent maintenance obligation and a
  competitor to the FFI; a convenience a program may take or leave belongs to a package, Rebel's or
  the program's own.
- **Not a systems language.** This is a high-level language with an excellent C FFI. Low-level work
  is delegated to C. The runtime itself will be written in C.
- **Not for the web, for a long time.** Frontend needs a wasm target, the emitted C compiled to
  wasm by a C compiler: the runtime must be ported first (`runtime/runtime.c` read 577 errors for
  `wasm32-wasi` on 2026-12-03, panel 265), and wasm can't call native C libraries, which breaks the
  founding premise for a program that binds one; whether and how is M-online-compiler's question.
  A wasm code generator from the IR is refused (Part 6); until 2026-12-03 this bullet said *a wasm
  backend (a separate project ...)*. Backend needs concurrency, which doesn't exist yet. See Part 9.
- **No concurrency in v1.** This is the largest gap and it is deliberate.
- **Typed variable inspection stops at the values: no author's names, and no rendering inside the
  stopped process.** Line-level debugging works at every level: generated C
  carries `#line` directives and every build carries line tables, so lldb breaks on and steps
  through `.hero` source lines and a sanitiser names the `.hero` line. The variables are described
  at an `-O0` build (`heroes build -O0`, `heroes test`), the one an author debugs; `-O2` (`heroes
  run`, and `heroes build` by default since panel 270's R6, ratified 2026-12-10, so the binary
  somebody ships is the one fastest at run time) carries the line tables alone (panel 197; until
  2026-12-21 this read *(`heroes build`, `heroes test`)* and *`-O2` (`heroes run`)*, panel 197's
  ruling that `build` compiles at `-O0`, superseded in that sentence alone by R6). At `-O0` a
  stopped frame lists the author's bindings
  alone, the emitter declaring every slot it invented and every temporary `nodebug`, and one fixed
  formatter, `editors/lldb/heroes_lldb.py`, which the editor extension hands lldb-dap and lldb's
  own prompt imports in one line, shows their values in Heroes' syntax: a record, a `str`, a `[T]`,
  a `{K: V}`, a `T?`'s live arm and a variant's case (panel 213). What it does not deliver: the
  names stay mangled (`p` is `h4_p`, Part 8 item 12), Windows, where LLVM's `lldb.exe` does not
  start, and anything computed inside the stopped process: printing rich values is still
  `print`'s job.

  **AMENDED 2026-10-13 by panel 213's R10**
  (`docs/panel/213-a-stopped-program-shows-heroes-values-through-one-fixed-formatter-the-editor-loads-and-the-emitter-keeps-what-it-invented-out-of-the-debug-information.md`):
  the bullet read *"No typed variable inspection in v1"*, and its last sentence *"But `p x` shows
  a mangled C temporary, not a Heroes value"*.

---

## Part 3 — Toolchain

### 3.1 Backend: C emission (C11)

The compiler lowers to a three-address IR with explicit basic blocks (Part 10 step 6 — that stage
is the heart and it stays), and **emits C11 from the IR**, compiled by clang. Decided in panel 001;
the grounds are §1.11 and §4.19 — the FFI is the founding constraint — never optimisation, which
Part 2 rules out as a justification.

**What clang does for you:**

- **The full C ABI**, per target, maintained by people paid to get it right. Struct passing,
  varargs (including Apple ARM64's on-stack variadics), alignment — never your problem.
- **Header access.** `#include <sqlite3.h>` reaches `inline` functions and `#define` constants,
  and a function-like macro through a function of the program's own that calls it (§4.19, panel
  185 R1), and — the property that matters most — **clang verifies every `extern` signature
  against the real header**. A wrong FFI type is a compile error, not a runtime disaster.
- **Debug info.** `#line` directives map generated C back to `.hero` lines; lldb breaks on and
  steps through the author's source.
- The entire LLVM optimisation pipeline at `-O2` — a welcome side effect, not a reason.

**What the emitter must do (the obligations are ours, not clang's):**

- **Declaration ordering.** Heroes' top level is order-free with free mutual recursion (§4.2); C is
  not. Emit prototypes for all functions and `typedef struct`s topologically sorted by by-value
  containment, in deterministic order. **An edge is a field C lays out by value** — the property,
  never a list of permitted indirections (panel 023, measured). The earlier parenthetical here read
  "cycles are legal only through `[T]`" and was wrong in both directions: `record Scope { vars:
  {str: Scope} }` compiles at 8 bytes, and `record R { next: R? }` is `field has incomplete type`
  because a `T?` is by value and therefore **transparent** — it propagates the edge into `T` rather
  than breaking it. The property gets every row right without naming one, and it cannot drift when
  M-generics-library adds function values. A cycle over these edges is `no_size` (§4.17's class, panel 023); the
  same walk yields the order, so the checker computes it and the emitter only filters it.
- **Name mangling.** A Heroes identifier can collide with a C keyword (`default`, `register`) or a
  libc symbol (`index`, `y1`). Every user name becomes `h_<module>_<name>[_<typehash>]`; fields,
  variant cases and labels are mangled too; runtime names are `hero_*`; `extern` FFI names pass
  through unmangled by design. The rule lives in one place (the mangler).
- **Control flow as blocks.** One `goto`+label per basic block, an explicit entry `goto bb0` (the
  entry label is otherwise an unused-label warning), all locals hoisted to the function prologue
  (`goto` may not jump over declarations). A block is emitted **only if some edge targets it**:
  the IR's own `preds` decide, which keeps `-Wunused-label` alive as a check that the emitter's
  `goto` edges agree with the IR (panel 020 — a predecessor-less join block warns on a *correct*
  program, and `-Wno-unused-label` would hide the emitter bug along with it).
- **`#line` when the instruction's line differs from the current effective line** — not per
  statement, and not per span change: `#line N` anchors the *next* line and C then
  auto-increments, so a Heroes line lowering to K C lines drifts by K−1. Restored to the generated
  file around synthetic cleanup code, so lldb never blames user lines for housekeeping —
  which means the restore directive carries the printer's **own output line count**, making a
  newline-counting writer structural rather than incidental (panel 020, measured against
  `tools/spike/01-first.c`, out of the tree since 2026-10-25 and read at `a126f7a60`, which
  advertised `:2` and delivered `:6`). Debugging the emitter
  itself is the *author's* activity, not the tool's capability: it is three lines in the emitter's
  test helper, and `--no-line` is refused by CLAUDE.md §10's stopping rule (panel 016's watch
  list, settled in panel 020).

  **AMENDED 2026-10-10 by panel 200's R4** (defect 472;
  `docs/panel/200-a-counted-slot-is-released-by-its-address-and-the-emitted-program-s-other-routes-are-ruled.md`):
  the sentence read *"Restored to the generated file around synthetic prologue/cleanup code"*.
  The prologue now carries the function's own line: the thread guard, every declaration and its
  zero, and the `goto` to the first block are **one physical line** under one `#line`, so a
  `step` into a function and a breakpoint on it stop on its `function` line, which is the
  function's header and not a statement the author wrote that runs. One line, because a second
  under the same `#line` would claim the author's next line, and a `#line` before each grew the
  seed by 28% (the sitting's critic); written as one, the compiler's C fell from 48,311,651 to
  47,091,837 bytes and from 1,535,984 to 1,207,560 lines. The exit and the cleanup stay the
  generated file's (defect 335), and since defect 540 a retain or a release inside a line is that
  line's, the exit's retain and sweep excepted.

  **AMENDED 2026-10-17 by panel 219's R1** (issue 2086;
  `docs/panel/219-the-seed-is-the-compilers-emission-with-a-re-anchoring-line-joined-to-its-anchor-and-a-file-name-written-where-it-changes-for-every-program.md`, sat 2026-10-17),
  for every program and with no profile: **a restore that would re-anchor the very line the
  previous C line sits on is not written, and its C line is joined onto that one**, one space
  between (`compiler/emit/line_join.hero`), never onto a directive, a preprocessor line, a blank
  line, a line holding a newline or a `//`, and never such a line onto another; and **a `#line`
  names its file only where the file clang presumes changes**, `#line N` alone elsewhere (C11
  §6.10.4; `compiler/emit/line_name.hero`), the presumption reset after a line the emitter
  writes that carries a `#line` of its own. The compiler's own C, emitted from one tree by each
  writer, fell from 52,044,067 to 25,897,631 bytes, from 1,405,494 to 260,108 lines and from
  628,232 directives to 55,539; the rule applied to the first file gives the second byte for
  byte, the two objects without `-g` are one, and under `-gline-tables-only` the line table names
  the same file and line at every address, 0 of 1,348,372 differing (measured 2026-10-17, lane
  s4). **What an author sees move**: on the exit-2 path, clang's C column, a C column before and
  after, and its quoted excerpt, which is now the whole Heroes line's C, and none at all past
  4,096 bytes, where no reader of clang's words rests on it since defect 2117; and C-line
  coverage by hand, which `llvm-cov` reports on the C file under either writer (the sitting's
  critic).
- **The `@` parameter is a pointer parameter, and the body works through it** (panel 196's R1,
  ratified 2026-10-06). The callee is handed a `T *p_l`, and its every read and write of `l` is
  `(*p_l)`, the caller's place itself: no local copy, no copy-in, and `Op::CopyOut` writes no C,
  the IR keeping it as the point the place is the caller's again. An element argument is handed
  the element's own address after its array is unshared, one unshare per array step, written
  right before the call once every argument is computed. §4.8's copy in, copy out stays the
  meaning because an `@` place is exclusive: `f(@x, @x)` cannot arise, because panel 010 made two
  `@` arguments of one place a compile error (defect 011), and a by-value argument whose header
  the same call writes through `@` is retained for the call and released after it, so the
  callee's write copies the block the argument still names. Until panel 196 the convention was
  panel 020's, a prologue `T l = *p_l;` and `*p_l = l;` at every `CopyOut`, in parameter order,
  and an element was read into a temporary stored back after the call: inside Heroes the same
  meaning, but to C two addresses, and a library that keeps one (zlib's stream, libuv's handle)
  was handed a frame that died when the call returned (defect 413).
- **UB is not a diagnostic.** Arithmetic aborts via `__builtin_*_overflow` (§4.14) — whose
  overflow verdict is against the *destination* type, not the operands, which is why Part 7's
  `c_int` will move the threshold from 2⁶³ to 2³¹ with no visible change at the call site — every
  type-system-proven-unreachable point gets `hero_unreachable()`, and generated C compiles with
  `-Wall -Werror=return-type -Werror=uninitialized -Werror=format -Wconditional-uninitialized
  -fno-strict-aliasing`. `%` is guarded exactly like `/`: `INT64_MIN % -1` is UB too, and on arm64
  it does not trap — it returns a wrong answer at exit 0. A missing return after an
  exhaustive `match` must not become whatever `-O2` feels like, and a missing return anywhere else
  is a Heroes diagnostic (`missing_return`) rather than a clang error naming a mangled symbol.
- **Determinism.** Same input → byte-identical `--emit-c` output, enforced by a double-emit diff in
  CI from the first emitting milestone. The bootstrap fixpoint (Part 0) depends on it; no
  timestamps, no absolute paths, no hash-seeded orderings anywhere in the pipeline — and the
  emitted C **never mentions the output path**, so it is the same bytes on stdout and in `-o a.c`.
- **`f64` literals emitted round-trip-exact** (`%a`).
- **Where the runtime comes from**, since an installed compiler has no repository above it:
  `$HEROES_RUNTIME`, then `runtime/` under the working directory, then, for each ancestor of the
  executable nearest first, its `runtime/` and then its `share/heroes/runtime`, where a Homebrew
  formula or a Linux package lays a program's files out (panel 270's R4, ratified 2026-12-10;
  feature 3226; until 2026-12-21 an ancestor's `runtime/` alone, and the walk went on past an
  installed runtime to a checkout's above it). **The walk reaches `/`, and that is kept**, the
  question panel 270 queued, answered on this Mac on 2026-12-21 with a compiler installed under a
  home folder at `.local/bin/heroes`: its runtime in `.local/share/heroes/runtime` is found before
  a checkout's `runtime/` standing in the home folder itself; with none installed that checkout's
  is taken, and one of another release is refused by its stamp, saying which. The walk asks the
  executable's own ancestors alone, so past the working directory's `runtime/` a checkout's is
  reached only where its folder holds the executable. The header defines `HERO_RUNTIME_ABI` and every generated translation unit
  `_Static_assert`s it, because a directory named `runtime/` is the commonest thing in the world:
  measured, a decoy replaced the contract with **zero warnings under `-Weverything`** and printed
  `0x1e` where `30` was expected (panel 020). The cached `runtime.o` is keyed on the contents of
  `runtime.c` and the header, plus the flags — a stale relink is otherwise silent — and one `.o` is
  correct across `-O0`, `-O2`, `-flto` and the sanitisers.

Pipeline:

```
heroes build prog.hero        # emit build/<hash>/prog.c, clang at -O2, link runtime.o
heroes build prog.hero -O0    # the same at -O0, the build an author debugs
heroes run prog.hero          # same at -O2, then execute (the dev loop)
heroes build --emit-c ...     # stop at the C and read it (stdout, or -o)
```

Requires Xcode Command Line Tools for clang and the linker. macOS provides no static libc, so
`-static` will not work; binaries always link dynamically to `libSystem`.

**macOS note that survives from the QBE era:** Apple ARM64 passes variadic arguments on the stack —
under C emission this is entirely clang's problem, which is part of the point.

### 3.2 Alternatives that were considered and rejected

Document these so they don't get relitigated:

- **QBE** (`https://c9x.me/compile/`) — the primary backend for most of the design process, rejected
  as primary at panel 001 and as a second backend by the author on 2026-12-03 (Part 6, *A code
  generator that reads this compiler's IR*; panel 265). "LLVM but simple": in its release 1.3
  (2026-06-01) 16,104 lines of C in 37 files, its tests and tools left out (13,186 in 1.2; panel
  265's critic, counted from the release tarballs), a textual SSA IL, a fuzz-tested C ABI, register
  allocation, and non-SSA temporaries (you never construct SSA or emit `phi`). It targets amd64
  (Linux, macOS and, since 1.3, Windows), arm64 and riscv64; its `arm64_apple` target handles Mach-O
  symbols and Apple's on-stack variadics. Rejected as primary for the reason §1.11 records: **no
  headers on the route from this IR** — QBE's IL has no way to include a C header, so every FFI
  signature would be transcribed by hand with nothing verifying it, and macros and `inline`
  functions are unreachable; `cproc` by Michael Forney, a C front end over QBE, reads headers
  itself, which is why M-standalone-compiler was to weigh it as a C compiler, a row retired into none
  on 2026-12-08, the C toolchain staying the machine's (M-delivered-toolchain's decision 3; until
  2026-12-21 this said *may weigh*, panel 270's R7). Its debug information is
  line tables, through the `dbgfile` and `dbgloc` directives since 1.2; no DWARF for variables or
  types was found on its pages (read 2026-12-03). It was originally chosen *for the learning value*
  (contact with basic blocks and registers), and decision 6 kept that lesson as its second reason
  for a second backend; the hand-written spikes left the tree on 2026-10-25, and where the lesson
  goes now is the author's (CLAUDE.md § 4), asked with panel 265. Chapter 63 of DoctorWkt's *A
  Compiler Writing Journey* writes a QBE backend for teaching. Until 2026-12-03 this bullet called
  QBE *the scheduled second backend now (Part 7 item 14)*, gave it *~12k lines of C* and *no DWARF*,
  and named reference implementations *if that day comes*.
- **LLVM (C++ API)** — rejected. It does not solve the FFI, it makes it worse: LLVM IR sits *below*
  the ABI, so you decide struct passing, varargs and alignment yourself. Plus a multi-GB dependency
  with an API that churns every release, mandatory SSA construction, and manual DWARF.
- **LLVM IR as text (`.ll` → `clang file.ll`)** — viable, and interesting for learning SSA, since
  you can inspect passes with `opt`. Still leaves ABI work. Refused as a code generator from the IR
  by Part 6's row (panel 265, 2026-12-03; until that day: *A possible future third backend*).
- **MIR** (~20k lines, C API, ~70% of `gcc -O2`), **libgccjit** (excellent ABI handling, but GPL and
  requires `--enable-host-shared`), **Cranelift** (good, but really wants a Rust frontend; note
  that its reputation for "memory optimisation" is a misreading — it's optimised for *compile speed*
  and verifiability, and its memory work is about wasm linear-memory bounds checks, not about your
  language's memory model).
- **wasm** — rejected as primary because **wasm cannot call native C libraries**, which destroys
  the "don't write a stdlib" premise; a wasm code generator from the IR is refused by Part 6's row
  (panel 265, 2026-12-03; until that day this bullet opened *interesting as a future backend
  (sandboxing, runs in browser, and structured control flow makes for a genuinely instructive
  relooper problem)*). The emitted C compiled to wasm by a C compiler is a target, not a backend,
  and M-online-compiler's question: on 2026-12-03 the emitted C of `examples/nbody` and
  `examples/sqlite` compiled to `wasm32-wasi` objects with their bindings checked (`zig cc`), and
  the runtime did not (577 errors).

**Why C11 emission won** (formerly "Emitting C99 — the fallback"): zero ABI work,
`#include <sqlite3.h>` gives the FFI for free *with verification*, `#line` gives debugging, and the
lineage is the strongest in the business — the first C++ was `cfront`, a C emitter, as were Nim,
Vala, Chicken Scheme, Cython and early Haskell. The compile toolchain is clang only. TinyCC builds
and passes its tests on Apple Silicon by its own CI (`test-aarch64-osx` on `macos-15`, read
2026-12-03), and names no `__builtin_add_overflow` and no `__builtin_classify_type`, both of which
this emitter writes, so the C it could compile would be a second emission
(`docs/roadmap/milestones/M-standalone-compiler.md`, a row retired into none on 2026-12-08, the C
toolchain staying the machine's); `zig cc` compiles the emitted C for other
targets with its bindings checked (panel 265), and whether a program crosses to a machine its
compiler does not run on is M-microcontroller-verdict's question (decision 820 refused
cross-compilation on 2026-09-03). Until 2026-12-03 this sentence read *(`tcc` is not usable on
Apple Silicon; `zig cc` remains interesting for future cross-compilation)*.

### 3.3 The compiler must be a library

Conventional compilers are one-shot programs: run, read files, emit binary, exit. But several
features here require *interrogating* the compiler and receiving answers: expanding a typed hole,
generating a module outline, canonical formatting, and eventually a language server.

**Write the compiler as a library with a thin CLI on top.** The library exposes operations: give me
the AST of this file, give me the outline, pretty-print this function, type-check and report. The
CLI is one client among several. This is not extra work now — it is just not writing a `main()` that
does everything — but retrofitting it later is painful.

### 3.4 Implementation language: Rust, in the Cyclone subset

**Decided: Rust** (the author's preference, and second in the original comfort list). Enums with
payloads plus exhaustive `match` fit an AST exactly, and ownership *enforces* the no-aliasing
discipline Heroes has by construction. The bootstrap compiler is scaffolding with an expiry date:
at the fixpoint (Part 0) it is archived and never maintained again.

It is written in the **Heroes subset of Rust — the Cyclone rule** (named for the precedent in the
appendix: references only as function parameters, never in structs or return types, which
eliminates lifetime annotations entirely and maps 1:1 onto Heroes' `@` parameters):

- **Forbidden**, enforced by `clippy.toml` and `#![forbid(unsafe_code)]`: `Box`, `Rc`, `Arc`,
  `RefCell`, `Cell`, `HashMap`/`HashSet` (nondeterministic iteration breaks the fixpoint — `BTreeMap`
  only), stored closures, `dyn`, trait bounds on generics, references in data structures.
- **Allowed**: owned `struct`/`enum` + exhaustive `match`, `Vec<T>` → `[T]`, `BTreeMap<K,V>` →
  `{K:V}`, `String` → `str`, `Option`/`Result` → `T?`, `?` → `?`, `&mut` **only as a parameter** →
  `@`. Iterator/`Option` closures are fine (expressions, not stored state). Links are indices, never
  references.
- Every necessary violation carries `// PORT-DEBT: <reason>`. The count is the measured distance
  from self-hosting, it must not ratchet upward, and each entry is a design finding about Heroes —
  the same way Part 8's warts were found by writing real programs.

### 3.5 The tool is one command

One executable, `heroes`, with subcommands — the `zig`/`cargo` model, and the direct corollary of
§3.3: one library, one thin CLI, many subcommands. **A second binary never exists**; neither does a
Makefile, a script, or a separate formatter/test-runner/LSP/package tool. Inspection is flags
(`--dump-tokens`, `--dump-ast`, `--dump-ir`, `--emit-c`, `--emit-asm`, `--pipeline`), not
subcommands. `heroes run` is the dev loop: emit C, clang, execute, hash-keyed cache in `build/` —
the runtime compiles once and never at the user's initiative.

Dependencies, honestly: with no standard library imposed (§1.11), a dependency is a link flag
declared in the source next to the `extern` that needs it, or a package the program's catalogue
names, placed by `heroes add` and `heroes fetch` — inside the same binary.

***A per-project file is admitted once, as the program's catalogue*** (panel 235, the author's
call of 2026-11-07, recorded `retro-record` and ratified the same day; examined and deliberately
unplaced from panel 056, ratified 2026-08-15, until then). `heroes.toml` holds the dependencies a
`use <name>/…` reaches, each with its source, its exact version or tag and its fingerprint, and the
address of the index the verbs read, and nothing else; a program that reaches none has none. Panel
056's second condition, *no string in the file also in a `.hero` file*, cannot hold for a file whose
entries the `use` lines name; its purpose is kept as the admission's falsifier: **deleting or
mistyping an entry never changes which module compiles, only whether the program builds**, which
holds only where a `use` without brackets never reaches fetched code and every source is checked
against its fingerprint, a `path` entry being the one exemption and told at every build. **What a
fetched build of that entry's package refuses of what its headers read is told beside it**, a note
naming the refusal's code, at no change of exit (panel 244's R4, feature 2460), so the package's
author meets in their own build what a consumer would: measured on 2026-12-21 over the golden cases
holding a fetched package, built again through a `path` entry, a header reading outside the
package's folder (`package_reads_outside`) and one the package does not ship
(`ffi_missing_header`), the other refusals R4 named being made by both builds or noted already
(defect 2446). `check` asks clang nothing, so it is told by `build`, `run` and `test`. Every
other per-project file stays examined and unplaced, its three conditions kept on
M-package-manager's page (panel 056's: one key, not two, a `prefix <dir>` from which `-I` and `-L`
are both derived; no string in the file also in a `.hero` file; one named binding that `pkgconfig
"<name>"` and one command line cannot build).

One declared exception with an expiry date: `cargo build`/`cargo test` build *the compiler* until
the fixpoint (as Zig's contributors use Zig's build system while users type only `zig`); after M-selfhost-fixpoint,
`heroes` is the only command for compiler development too.

---

## Part 4 — The language specification

### 4.1 File structure

One file is one **module**, and the file you compile holds `main`. `use geom`
binds `geom` to the declarations in `geom.hero` beside it, written qualified
(`geom.dist2(a: p, b: q)`, `p: geom.Point`); every module you name needs its own
`use`, which `as` may rename (`use syntax/decl as sd`), there is no wildcard, and modules may not
form a cycle (corrected 2026-11-06, panel 234's R11).
**Corrected 2026-11-19** (panel 252's R1, ratified that day): modules may form a cycle, a face
and its private module included; `module_cycle` left the language, and a constant defined
through itself or a record held by value through itself stays refused by its own check,
`constant_cycle` or `no_size`, wherever its modules stand.
A program's C is cut by module (panel 093; panel 202 R1, ratified 2026-10-10):
`build` and `run` compile one unit per module, prototypes across them and each
unit cached, and each unit reads the headers of its own module's groups and of
the group records it spells, never another module's, which every probe of the
headers asks alike, each such record laid out as its own module's unit lays it out
(§4.19; panel 239's R4, ratified 2026-11-09). `heroes test` compiles a unit per module too, the root's
`main` running every module's tests (panel 202 R3, defect 560), and `--emit-c`
writes the whole program as one `.c`, which is the seed's bootstrap, refused at
exit 1 where that file cannot mean the program the units build: where it does
not compile, or where a module's binding means something else in it, each asked
of clang (defect 453, `cli/one_file.hero`).
Where the program reaches the platform layer that file ends with one `#include
"platform/<member>.c"` for each C member it reaches, in the order `runtime.c`
names them, the same bytes on every platform, so `clang -I runtime <file>.c
runtime/runtime.c` builds it with no flag and no other file named, the seed's
own line (panel 270's condition 9; `cli/layer_carried.hero`). Two things the
line does not hold: a member written in Swift, on macOS alone, whose object is
named after it, which the file says and clang repeats there; and, for a MinGW
target, the system's libraries by `-l`, which the line owes itself.
This paragraph said *`heroes test`
and `--emit-c` read the whole program as one `.c`* until the same day; it said
*the whole program is still emitted as one `.c`* until 2026-10-10, stale since
panel 093 made `build` per module, and it read "one file, one program, **no
modules in v1**" until panel 031.

```
## Section title
#
# Prose in **markdown**. See `dist2`.

# Doc comment for the entity directly below.
name = entity: type
    body
```

- `#` starts a comment to end of line. There are no block comments.
- **Comment content is markdown.** Not enforced, but the compiler knows and reuses it. Rationale:
  markdown is the format LLMs are trained on more heavily than any programming language. This is not
  aesthetics, it is choosing the format the primary reader reads best.
- **A comment adjacent to a declaration *is* its documentation.** No separate `///` form. A blank
  line between comment and declaration makes it an ordinary comment. This is Go's rule, proven at
  ecosystem scale, and it saves a form from the budget. Its shape is spec § 1's: a first sentence
  that stands alone, then one `` - `name`: `` line per parameter in the signature's order; a `test`
  with a comment directly above it, titled with a function's name and a colon, is that function's
  example. `heroes doc` prints a module's reference from them and refuses a comment whose parameter
  lines do not name each parameter once, in order (M-rebel-library's decisions 13 and 22; panel
  253's R2).
- `##` is a section heading — reads as both "comment plus markdown h2" and, visually, as a heading.
- The compiler reuses doc comments in `???` output, in error messages, and in `outline`.
- Entry point: `function main()`.

### 4.2 The four entities

Everything at top level starts with its **kind**. One form (panel 018):

```
kind NAME …
    body
```

`constant` declares a value, so its name takes `: type`; a `function`'s parameter list attaches
directly to its name, as at the call site (`function dist2(a: Point, b: Point) -> i64`).
`record` and `variant` *are* type definitions rather than values, so nothing follows the name.

```
constant MAX_DEPTH: i64
    64

function dist2(a: Point, b: Point) -> i64
    dx = a.x - b.x
    dy = a.y - b.y
    return dx*dx + dy*dy

record Point
    x: i64
    y: i64

variant Token
    num
        v: i64
    name
        s: str
    plus
    times
    lparen
    rparen
```

**Rationale for the uniform entity form.** The previous iteration used `= st` / `= en` / `= fn`,
which was uniform in *prefix* but not in what followed: a value on the same line for constants, an
inline list with separators for enums, an indented block for structs, an inline signature plus block
for functions. Four shapes. The entity form makes it genuinely one shape, and buys three things:

1. **Variants with payload become natural.** A variant case *is* a small record, so it is written as
   one — no `|` separator syntax, no special case. Products and sums are finally symmetric in the
   surface syntax, not just in the theory.
2. **`=` and `@` separate cleanly**, which *deletes* a rule rather than adding one. See 4.4.
3. One shape means less spec and less hesitation.

**Rationale for the keyword-first shape** (panel 018 — the `name = entity` iteration between the
two). The `=` iteration had litigated only what *follows* the keyword; which side of `=` the keyword
sits on was a first visit, and the evidence all pointed one way. `name = entity` made `=` carry two
productions, left `test "…"` and `extern` outside the shape, and kept two headers ending in
non-enders (the panel-007 terminator patch existed only for them). Keyword-first with the parameter
list attached to the name (`function dist2(a: Point, b: Point) -> i64`) deletes three compiler
special cases, keeps `=` mono-semantic ("binds once, forever" is now globally true), unifies all six
top-level heads, measures −8 spec tokens, won the blind experiment (pre-registered 55% vs 45%
whole-file first-try), and is the Pascal→Go→Carbon mainline — while `keyword = name` is attested in
zero of seventeen shipped languages checked. `=` at top level is gone entirely: a declaration is not
a binding, and the surface stops claiming it is (this also retires §4.13's old complaint that
`dist2 = function: …` said "dist2 *is* a value you can pass"). The Python suite colon stays out
(E-vs-F, pre-registered both ways, first metric-2 run is the tiebreaker) but is caught with a
`Certain` fix, since it is the top predicted slip of the colon-less shape.

**Rationale for the vocabulary.** `record` and `variant` are a matched pair from the same tradition —
product and sum, the two ways types compose — from Pascal's *variant record*, carried into ML, and
today into Java and C# `record`. The rejected alternatives:

- `structure`/`enumeration` (from C) were a mismatched pair that hid the symmetry. Worse,
  "enumeration" means *a list of names for integer constants*; ours carries payloads, so it is a
  sum type, and `enumeration` described only the degenerate case.
- `union` (the machine-level word) misreads badly: C's `union` is **untagged**, hence unsafe, while
  ours is tagged with exhaustive `match`. A reader seeing `union` expects the dangerous thing.
- `subroutine` was considered because at the machine level it is accurate — the backend emits the
  same `call` either way, return value or not, and the mechanism is Wheeler's 1951 subroutine. Rejected because in FORTRAN, BASIC and Pascal tradition `subroutine`/`procedure`
  specifically means *returns nothing*, and unlike `procedure` the word was never rehabilitated as
  an umbrella term. Also it would put three theory-level words next to one machine-level word.
- `function` is kept as the modern de-facto umbrella (C, JS, Python, Rust), and it is a single
  token. `procedure` (validated as an umbrella by Odin and Nim, which reserve `func` for
  *guaranteed-pure* functions) and `routine` (Eiffel's explicit umbrella) are acceptable
  alternatives if the purity connotation of "function" grates. Note: `structure` and `enumeration`
  are probably 2–3 tokens each, while `function` and `constant` are single tokens — so if the words
  are ever shortened, shorten those two and leave the others.

**There is no `variable` entity.** Mutable globals are forbidden (locality). Mutable bindings exist
only as locals.

**Declaration order does not matter, but a group's** (panel 204, ratified 2026-10-10). All
top-level names are visible throughout the file. No forward declarations, mutual recursion is free,
and the model can emit functions in any order. The one order that reaches C is that of a module's
`extern` groups: C reads the module's headers in the order its groups are written (§4.19), so a
header that needs another's names is written below it. This paragraph said *declaration order does
not matter* with no exception until 2026-10-10, while the order of two groups already decided
whether a program built (panel 091, defect 563).

### 4.3 Types

| Type | Meaning |
|---|---|
| `i64` | 64-bit signed integer |
| `f64` | 64-bit float |
| `bool` | `true` / `false` |
| `str` | immutable UTF-8 string |
| `[T]` | dynamic array |
| `{K: V}` | map |
| `T?` | fallible: a `T`, or an error |
| `()` | no value — the return type of functions that return nothing |

**Eight integer types** (author decision 2026-08-12, `docs/panel/042`; landed at
`M-sized-integers`): `i8 i16 i32 i64` signed, `u8 u16 u32 u64` unsigned. `int` is **not** a word in
this language — it carries forty years of conflicting widths, so a reader must know the platform to
know what it means, where `i64` is ambiguous to nobody. A literal takes the width its context asks
for and is an `i64` where nothing asks; overflow aborts at every width; `s[i]` is a `u8`;
`to_<width>` converts, returning `T?` — and the naming is panel 017's rule applied rather than a
new one: it renamed `.str()` to `to_str` so *"the three conversions share one scheme and a model can
derive the third from the two the spec already lists"*, and a family called `fit_` broke exactly
that. `to_i64` takes an `f64` too, so **the name says whether a conversion can fail**: `to_str` and
`to_f64` cannot and give a value, every `to_<width>` can and gives a `T?`.

**128-bit integers are refused, and the reason is C rather than taste** (measured 2026-08-13).
`__int128` is a clang extension outside the C standard §7 emits, and one no other C compiler
this project may ever target is obliged to have (the leg that read *"§7 says C11"* was retired by
panel 047, which moved the build to `-std=gnu11`); C cannot express a literal above 2^63 at all
(`integer literal is too large to be represented in any integer type`), so the emitter could not
write a constant; and `inttypes.h` has no `PRId128`, so the runtime could not print one. Against
that, §1.11 gives no pull: no C header declares a 128-bit integer in a portable API, which is what
justified all eight of the widths above. **What would make this row wrong**: a header this language
must bind that declares one — and the falsifier goes in `tests/golden/` the day it appears.

**This paragraph said the opposite until 2026-08-12 and the correction is the record, not a
rewrite** (panel 043). It read *"One integer type only. No `i8`, `u32`, `usize`… Keep them out of v1
without debate"*, and the fear behind it was real but misdirected: what makes widths expensive is
C's **promotion lattice**, the silent conversion that decides what `a + b` means before either name
is read. §4.3 forbids implicit conversions outright and always did, so there was no lattice to
specify — the whole addition came to **+188 spec tokens**, against the "most expensive spec item
that exists" this paragraph warned of. The half that was true is preserved above: conversion rules
are where the errors live, which is why every one of them is written and none is inferred.

**No implicit conversions.** `1 + 2.0` is a compile error. Convert explicitly: `to_f64(x)`,
`to_i64(x)`.

**Character literals are `i64`.** `'+'`, `'0'`, `' '`. No new type, no conversion, ~70 lines in the
lexer (the original text said "one line"; the measured cost is on record in panel 008).
**Rationale:** the first lexer written in this language contained `c == 43`, `c >= 48 && c <= 57`,
`c == 40` — seven magic numbers in twenty lines, and writing `43` for `+` is an error no compiler
can catch. This was judged the best benefit-to-cost modification in the entire review.

**Escape sequences: six, split by context** (panel 008, `\r` added by panel 066), **and a seventh
in a string alone** (panel 192, below). In a string:
`\n` `\t` `\r` `\\` `\"`. In a character literal: `\n` `\t` `\r` `\\` `\'`. A `'` needs no escape
inside a string and a `"` needs none inside a character literal, so **each character has exactly one
spelling** — §4.15's canonical-form rule survives into the literals. A character literal therefore
holds exactly one *character*: one ASCII character or one escape, so `'\n'` is four source bytes and
one character.

**`\r` is the sixth, and it entered on the programs rather than on the compiler** (panel 066).
Panel 008 refused it and was right for the question it heard — lexer-side need, before any FFI
existed. What reopened it is the program side, and all of it was executed rather than argued: byte
13 is **unspellable by any composition of the language's inventory**, so no pure-Heroes program can
write the line terminator of any CRLF protocol a C binding reaches; `"…\r\n"` failed with a
`certain`, machine-applicable fix that rewrote the **correct** program into `\\r` — wire garbage;
and a raw CR pasted into a literal compiled silently, survived `fmt` byte-for-byte, and rendered
invisibly, so retyping the visible text dropped the byte and still compiled. That last one is the
thesis inverted and it is why **a raw carriage return inside a literal is now itself a
diagnostic**, with `\r` as its certain fix: the escape is what made the repair writable.
**The freeze is not touched**: `\0`, `\xNN`, `\u{...}` and octal still need a panel, on the
interior-NUL ground below, which `\r` — one fixed byte, 13 — cannot reach.

**`\u{1b}` is the seventh, and it writes only what a string refuses written as itself** (panel 192's
R2 and R5, ratified 2026-10-05; defects 251 and 283). A string and a comment refuse, raw, every
control character but the line end (a comment keeps the tab, and a string's tab is `\t`), the
twelve Bidi_Control and U+2028 and U+2029: three Unicode properties, each a fact about the code
point, because a raw ESC drove the terminal of whoever printed the file, an override in a string
drew the code after it as text inside it, and retyping what a screen shows lost each one, panel
066's trap for every byte but the one it refused. The rest of Default_Ignorable stays legal raw,
since real text spells with it: the joiners, the variation selectors, the tags. Such a refusal's
`certain` fix needs a spelling inside the literal, as `\r` gave the carriage return, so a string
writes one of these characters by its code, `\u{1b}`, **and nothing else by it**: lowercase hex
with no leading zero, any other spelling refused with a `certain` fix to that one; a character a
letter escape writes takes the letter (`\u{9}` is `\t`); one a string holds as itself takes the
character, a `guess`; never 0 or a surrogate; not in a character literal, which is its character's
number, nor in a group head's string, whose judge refuses the character. So each character keeps
the one spelling of the paragraph above, at the cost the sitting names: a zero-width space has one
legal spelling, the invisible one. A comment writes such a character by its name, `<U+202E>`, the
form a diagnostic shows it in, and a character literal by its number, `27`.

**The backslash is reserved**: any other character after it is a compile error whose diagnostic
names the legal escapes and carries a `certain` fix. This half is the point. Without it,
`print("a\nb")` compiles and prints four characters — a plausible model mistake that is *not* a
compile error, which is the thesis inverted. Go, Rust and Zig all error on unknown escapes from day
one; C's permissiveness is what Python has been unwinding since 2016. **The set is frozen**: `\0`,
`\xNN`, `\u{...}` and octal escapes need a panel, because they can produce an interior NUL, which
silently truncates every C call and voids §4.20's guarantee that `.cstr()` is free. **Panel 192
opened it for `\u{...}` alone, within its bounds above**, where it writes no NUL; `\0`, `\xNN` and
octal stay frozen. Since that sitting the interior NUL itself has a guard at the boundary, §4.20's
one bit, because a file read whole and a binding's own C each made one with no escape at all.

**Known residual trap** (found in implementation, panel 008; widened by 066): `"C:\temp"` cannot be
made loud — `\t` is legal, so the path silently becomes `C:<TAB>emp` — and since `\r` landed,
`"C:\results"` joins it, which is worse for being a common path-initial letter. The trap set is
exactly the legal escapes whose letter starts a plausible word: `\n`, `\t`, `\r`. Every language
with C-style escapes carries this; the remedy is raw string literals, which are not v1 material.
Recorded in Part 8.

**Strings** are immutable UTF-8, **indexed in bytes**. `s[i]` yields a `u8`. Iterate
characters with `s.chars()`, which yields single-character `str`. Slicing that lands mid-sequence is
an error. Do **not** introduce an indexable `char` type — that is the trap Python 3 fell into. (The
`byte` type was removed: it existed only to index strings, and `i64` does the job. One fewer base
type; the memory waste is irrelevant here.)

**Structural equality on everything.** `==` works on ints, strings, records, variants, arrays, maps,
recursively. **Rationale:** this was an *omission* discovered in review, and defining it removes
code — all the hand-written predicate functions the earlier code was forced to invent
(`is_plus(t)`, `is_times(t)`) collapse into `ts[p] == .plus`. A rule that deletes code.

### 4.4 Bindings: `=`, `@=` and `@`

Three symbols, and **no assignment operator exists**.

```
x = 5                 # immutable binding, type inferred
v @= 0                # mutable cell, type inferred too; `v: i64 @= 0` writes it
v @ v + 1             # re-binding — never has a type
vv @ v + 1            # ERROR: `vv` was never declared
```

`=` binds once, forever. `@=` declares a cell, and `@` re-binds it (panel 209, 2026-10-10; until
that day `@` did both and the type was mandatory on the declaration to tell them apart). One rule —
`name SYMBOL value` — where `=` binds permanently, `@=` opens a cell, and `@` binds it again.

**Why `@`.** The journey: `::`/`:=` (rejected — two nearly identical symbols, visually confusable at
a dense screen), then `=`+`var` (rejected — `=` doing double duty reopens the typo hole), then `~`
(rejected — reads as "approximately", i.e. *imprecise value*, which is a misread of exactly the kind
that disqualified `^` reading as "raised to"), then `^` (rejected — reads as exponentiation, and
LLMs have seen a great deal of mathematics), then `|` (rejected — already means "or" in variants and
patterns, and would close off bitwise or and pipelines), then `§` (rejected — non-ASCII, see 1.10).

`@` reads as "at", and "at" in computing means *position, address, slot* — which is precisely what a
mutable variable is: a cell that right now holds a value and later holds another. `=` asserts an
identity; `@` indicates what is in a place.

**The visual weight of `@` is a feature, not a cost.** Mutations are the minority of lines and the
hard-to-follow part — they are the only lines that make behaviour order-dependent. A glyph that
jumps out is a marker, not noise. Same logic as `?` marking error propagation: make the non-obvious
flow visible.

**What tells a declaration from a re-binding, and why the type stopped being mandatory.** Until
panel 209 (2026-10-10) one symbol did both and the type told them apart: `x @ 5` alone did not say
whether it *declared* or *mutated*, a reader had to scan the enclosing block, violating locality, and
the hole let typos through silently:

```
total @= 0
for x in xs
    totl @ total + x      # ERROR: `totl` was never declared
```

`totl` is read on that very line, so an "unused variable" rule would not catch it; what catches it is
that `@` never declares. The symbol now carries the whole distinction: `@=` opens a cell and `@`
re-binds one, so the two line shapes are told apart by the symbol and not by the annotation, and the
type is optional on a cell as on a binding, inferred locally from the value (4.5). The sitting's blind
seat read both forms right in every trial, so the symbol's case rested on 1.2's tokens, about a
quarter of a declaration line, and on 1.5's uniformity, one rule for the two forms, not on a mistake
the old shape let through. The old reason's other half had already moved: spec § 5 says a write is
not a use, so a cell written and never read is unused, and since the sitting **a cell nothing
re-binds is a compile error too**, `never_rebound`, with a certain fix writing `=` — `v @= 0` with
no `v @ …` below it was a binding in disguise, which the compiler now says. Three shapes beside the
typo are told once each, with a certain fix: `v @= e` on a `v` already mutable is the re-binding it
was meant to be (`cell_redeclared`, write `@`); `p.x @= 1` on a field or an element is the write it
can only be (`declared_place`); and `totl @ …` on a name nobody declared is `unknown_name` with the
rename beside a guess that declares it (R9). What a cell's value cannot say — an empty container, a
bare `nullptr` where a handle was meant — is demanded at the birth, `cannot_infer`, and the cell
poisoned so the line that would have refused it says nothing more.

**All bindings must be initialised.** This is not a style rule — it **deletes an entire analysis
from the compiler.** In languages where `var x: i64` can be declared without a value, the compiler
must chase every control-flow path to verify `x` is assigned before use: that is dataflow analysis
(the same family as move checking). With mandatory initialisation the problem does not exist. One of
the cheapest decisions in the language. **One analysis of that family entered all the same, on
2026-09-25, and this sentence says which and why** (panel 177's item 3, route M (must)): a handle
read after the call that ended its life, on every path to the read, is refused at the read, decided
inside one function and never across a call. The sitting's compiler-engineer measured **327 code
lines** on its prototype; landed, with fields, elements, `transfers`, `retains` and `when` taught to
it, it is **500** non-blank lines of code outside comments and tests, 611 with its tests, across
`compiler/check/flow.hero`, `moved.hero`, `moved_walk.hero`, `moved_calls.hero` and
`moved_errors.hero` (measured 2026-09-25). It entered because §1.12 outranks this paragraph's
economy: defects 077 and 088 corrupted memory at exit 0 with no C in the program but the library's
own, and the run-time half alone (items 1 and 2) can only report a use the checker could have
refused. What this paragraph deletes stays deleted: that analysis reads no initialisation, since
there is none to read.

**Unused variable is a compile error.** Ten lines, catches typos, and useful in its own right.
(Go's rule.)

**Shadowing is forbidden.** Redeclaring a name already in scope is an error. Costs nothing, kills a
class of bug where the model believes it is referring to one variable and hits another.

**`@` also marks mutable parameters** — see 4.8. One symbol of change, at the declaration's `@=`,
at the re-binding, and at the parameter and its argument.

### 4.5 Type inference

**Signatures are always explicit. Inference applies only to locals.** This is *bidirectional type
checking*, which is the modern consensus over global Hindley–Milner inference, and the reason is
exactly ours: **errors stay local.** With global inference, a wrong type here surfaces as an error
thirty lines away. This was chosen for the right reason before the name was known.

Because there is one integer type, no implicit conversions, and mandatory initialisation, the type
is almost always derivable, for a binding and, since panel 209, for a cell. **The cases that are
not** are the "empty container" and, on a cell, the bare `nullptr`, a `ptr` where a handle was meant:

```
xs: [i64] = []
m: {str: i64} @= {}
db: CDb @= nullptr
```

Handle this in character with the rest of the language — the annotation is not a feature to learn,
it is something **the compiler asks for by name**:

```
error: cannot infer the type of `result` at line 3
  the map literal is empty, so there is nothing to infer from
  write:  result: {str: i64} @= {}
```

~15 tokens of spec, and the model doesn't have to *decide* anything: either it works, or the
compiler dictates the fix.

### 4.6 Fallibility: `T?`

**There is no `null`.** An `i64` is always a valid integer. Absence is a different type.

An earlier draft had *two* fallible types: `T?` for "normal absence" and `T!` for "something went
wrong", with separate constructors (`empty`, `fail`) and separate match arms. They were collapsed
because they are **the same thing** — a value that might not be there — and the only distinction was
*tone*, which is documentary rather than safety-relevant, since the compiler forces identical
handling either way. This removed ~90 tokens of spec and, more importantly, one *decision* from the
writer: you no longer judge whether your failure is "absence" or "error". Bonus: it freed `!` for
negation.

A `T?` is a built-in variant with two cases, `ok` and `err`:

```
function find(xs: [i64], target: i64) -> i64?
    for i in range(0, xs.len())
        if xs[i] == target
            return i
    return fail("not_found", "no such element")
```

Five operations, each with a distinct job:

| | Meaning |
|---|---|
| `match` | destructure — the only general way |
| `expr?` | propagate to caller (caller's return type must be fallible) |
| `.must()` | extract or abort — for tests and impossible cases |
| `.default(v)` | extract or fall back |
| `.is_err()` | boolean predicate — weakest member, first to cut |

**`.default(v)`, not `.or(v)`.** `|` means "or" everywhere in this language; using "or" for
"fallback value" would give one word two jobs — exactly the incoherence removed by dropping `or` as
an operator. There is a defence (both are "take the first if usable, else the second"), but a pun
costs the reader, and in a two-thousand-token language the reader learns *everything*, so coherence
outweighs resemblance to Python.

**Not an operator (`??`).** In JavaScript `a ?? 0 + 1` parses as `a ?? (0 + 1)` because `??` binds
loosely — easy to get wrong, and the result is a valid, different program. `.default(0)` binds
tightest, so `m[k].default(0) + 1` cannot be misread. Here method syntax beats an operator on
correctness, not taste.

**Errors carry a stable code plus a human message:** `fail(code, msg)`, and `e.code` / `e.msg`.
**Rationale:** tests were asserting on prose (`assert e.msg == "negative stock for A1"`), which
breaks when you reword a message and passes when you break the logic. The code is snake_case and
stable; assert on `e.code`.

**What that costs is measured, not confessed** (panel 034). `heroes mutate`'s `typo-code` operator
slips one character in a code — in the `fail` that builds it or the `e.code ==` that reads it back —
and scores **25 mutants, 0 caught, in both arms**: the only zero in an eleven-row table where
everything else catches 73–100% (`docs/measurements/004-error-codes.md`). The published magnitude is
the same shape: Eghbali & Pradel, *No Strings Attached*, ASE '20 — 42% of 204 real string bugs are
incorrect string literals, a widely used analyser finds 1 of 204, and 11% ever surface as an error
message. **The remedy is `constant`, not a language feature**: write the codes as constants and
compare `e.code == store.ERR_UNKNOWN_ITEM`, and a typo is `error[unknown_name]` today, locally, with
the owning module named — zero spec tokens, zero compiler lines. Typed errors would be better still
and their price is Part 8 wart 5's, not this section's.

**`?` applied to a non-fallible value is a compile error.**

**`ok(x)` is `fail`'s symmetric twin (panel 002, decided 2026-08-03).** Both are checked against
the *expected* type — the bidirectional ⇐ mode that §4.5 already commits the checker to for empty
literals, leading-dot variants, `return` and `???` — so `return ok(v)` where `T?` is expected, and
`fail(code, msg)` likewise. No implicit `T` → `T?` promotion exists, ever (Part 6): besides the
locality argument, it creates the `T??` level ambiguity under monomorphisation with `A := Expr?`,
the exact trap Swift had to patch with SE-0230 five versions in. In synthesis position (`x =
ok(3)` with no expected type) the diagnostic says: annotate. The appendix acceptance program is
written accordingly (eleven sites).

**No exceptions, ever.** This is the most instructive rejected feature, because exceptions are
**unbeatable on tokens**: zero cost at the call site (`save(x)` versus `save(x)?` plus declaring the
error in the signature). But the control flow is *invisible* — looking at `save(x)` you cannot tell
whether it can jump away, and neither can you tell from the signature. Zero locality, and it
produces precisely the class of bug that does *not* raise a compile error: an unhandled error path.
Tokens lose, and must lose. Also, unwinding across the C boundary is a source of undefined behaviour
and would require exception tables.

### 4.7 Control flow

**`match` is the only destructuring construct and the only conditional in the core.**

```
value = match e
    .num n      => n.v
    .variable x => env.lookup(x.name)
    .sum s      => sum_of(s.children, env)
    .product q  => product_of(q.children, env)
```

- **Exhaustive or compile error.** This is the point: a model that forgets a case hits a wall.
- **`_` as a catch-all arm is forbidden on variants.** Rationale: exhaustiveness exists so that
  *adding a variant breaks compilation*. With `_` allowed, the new case falls into the catch-all and
  nothing breaks — exhaustiveness becomes theatre. `_` remains allowed where exhaustiveness is
  impossible (matching on `i64`, on `str`).
- **`_` as a payload *name* is allowed.** `.num _ => []` is fine; `_ => []` is not. This distinction
  is not obvious and must be in the spec.
- **`|` in patterns is allowed:** `.plus | .times | .rparen => fail(...)`. This was deferred, but
  the `_` ban made it necessary — without it, one function had three arms saying the same thing.
  The two rules support each other; neither works alone. Note `|` still means "or", consistently.
- **An arm's body is one statement, inline, or an indented block** (panel 014,
  2026-08-04). `.num n => n.v` and `.ok _ => assert false` are the same shape:
  a single statement, and an expression statement's value is the arm's value.
  Blocks were already expressions ("a block's value is its last expression"),
  so this removes a distinction rather than adding a form — and with it the
  compiler special case that made `heroes fmt` delete an arm's `if` branches.
- **A jump is admissible as an arm body.** `break`, `continue` and `return`
  produce no value; the `match`'s type comes from the arms that can. They must
  **not** be typed `()` — RFC 1216 records that exact wrong turn ("some code in
  the compiler assigns type `()` to diverging expressions because it doesn't
  have a sensible type to assign to them"), and under `()` an `i64`-valued
  `match` with a `return` arm would become a type error. Rust types them `!`,
  Kotlin `Nothing`.
- **A `match` used as a value requires every arm to produce a value *or jump*.**
  As first written (panel 014) this bullet said "every arm", full stop, and it
  contradicted the one above it: `tag = match t` with a `.eof => break` arm is
  exactly the program the bullet above declares legal. Panel 017 resolved it for
  the bullet above — the compiler-engineer built all three typings and measured
  that typing a jump at all rejects every function whose body ends in `return` —
  and the value rule's payoff moves to where the silent program actually was: an
  arm whose body has type `()`, as in `_ => print(0)`, inside a `match` used as
  a value. That case needs no arm-specific rule at all; it is the ordinary
  ⇐-check against the expected type, which is why this rule now costs zero
  attributable lines. A `match` **all** of whose arms jump produces no value and
  is legal only in statement position. Declarations stay out of inline arm
  bodies — a name bound in an arm is a name nothing can read — and that rejection
  lives in the parser, so it is one diagnostic instead of the unused-binding
  message plus a second one.
- **A block's last line is a statement position, so a block or an arm whose last
  statement is an `if` or a `match` every branch of which leaves, leaves** (panel
  185's R4, landed 2026-10-03): it owes no value, as one ending on a `return` does,
  and its arm is a jumping arm; a *binding* of such a construct is still refused,
  since nothing reaches it. Since panel 184's R4 a branch leaves by `exit(code:)`,
  `assert false` or a `while true` with no `break` of its own as well as by a jump,
  and one predicate, the checker's `Outcome.leaves`, decides a function's end, a value
  arm and a value block (panel 185's R5); the lowering ends a value block, a value arm
  and the end of a function with a result with `unreachable` where the checker said so
  and the IR would run on, so no value is read that no path made. Only a jump refuses
  the statement after it.

**`if` takes only a `bool`** — it is sugar for `match` on a two-case variant, which is what `bool`
is. One line of spec covers all its behaviour. `else if` and `else` exist.

```
state = if t.done
    "[x]"
else
    "[ ]"
```

**Two loops, two words** (panel 018 — one keyword with two grammars was the same sin the entity
form fixed, and the old `for cond` sat on no prior while `while` sits on all of them; the `while`
trap left the registry and became a parser-position `Certain` fix on `for` without `in`):

```
while cond
    ...

for x in xs
    ...
```

Ranges use `range(a, b)`, a library function returning `[i64]` — not `a..b` syntax. One fewer
syntactic form. `break` and `continue` exist. No loop labels.

**Blocks are expressions**; a block's value is its last expression. This is one rule seen in two
places (`if` as expression, long `match` arms), not a second form.

**Trailing `if` was removed.** It was liked (`return i if xs[i] == t`) and it genuinely shortened
code, but the author asked for one defined way to do things, and it was a second form of `if`.
Accepted cost: a few functions grow by one line.

**`unless` rejected** — `unless ... else` is notoriously confusing even for humans, and it is a
second negation form when `if !x` exists.

### 4.8 Mutable parameters: `@`

```
function advance(@l: Lex)
    l.pos @ l.pos + 1

function read_number(@l: Lex) -> i64
    v: i64 @ 0
    while !l.at_end() && l.here().is_digit()
        v @ v * 10 + to_i64(l.here() - '0').must()
        advance(@l)
    return v
```

Semantics: **copy in, copy out.** The caller copies the value in, the callee mutates its own copy,
and on return the value is copied back. **Aliasing is not reintroduced** — nobody ever sees anyone
else's memory — and the `@` at the call site preserves locality: you can see on the line that this
argument will change. This is Swift's `inout`, which exists for exactly this reason.

**Stated in the specification as the place itself, since 2026-10-16** (panel 215's R3, ratified
that day): § 9 says *the callee works on the caller's place itself*, which is what the emitted C
has done since panel 196's R1, an `@` parameter being a pointer to the caller's place, and since
panel 215's landing a field is read through it in place too (`ir/in_place.hero`). The two
statements agree on every program this language accepts, because two `@` arguments may never
reach one place (below): copy in, copy out is the model the refusal is argued from, and the place
itself is what a reader, and C, sees. Why the sentence changed is the sitting's own file,
`docs/panel/215-a-group-records-padding-is-zeroed-where-c-receives-it-a-record-holding-a-lock-is-refused-as-a-value-and-rest-zeros-sentences-say-what-c-reads.md`.

**And a parameter may take the caller's place to read it alone, since 2026-10-18** (panel 217's
R1 to R5, ratified 2026-10-17, landed at M-readonly-lend): `function peek(l: Lex lent)` works on
the caller's place as an `@` parameter does, reads it and never writes it, and is called `peek(l)`,
unmarked, since nothing on the caller's line changes; the `@` at a call still marks every argument
the call may change, which is the locality this section argues for. It answers a function that
only reads a record holding a lock, which had two spellings and neither was true: a copy, which
panel 215's R2 refuses for a lock, and `@`, which claims a change. Its refusals are R2's, each
built by a seat: `@p: T lent`, which the specification's `Param` does not derive; the place
written or handed on to an `@` parameter, and returned or copied where the lock rule refuses a
copy (a copyable value copied out of it stays legal, the coordinator's decision of 2026-10-18 on
how R2 was built); a function of an `extern` group with one used as a value (§4.13; a function
of the program is a value of `(function(T lent) -> R)` since panel 261's R1); and an `@` argument
of the same call reaching the place, **nested in another argument included**, Hylo's rule: the unmarked
argument reads as a value taken where it stands, and the place would show a write the nested
call made before the callee ran. **An `@` beside a nested `@` of its own place stays accepted**,
measured 2026-10-18: `both(@p, bump(@p))` prints 4, both arguments marked and the nested call
returned before `both` runs, which is what copy in at the call reads too. The IR carries the
mode on the parameter's slot, which owes no copy-out, and the verifier refuses a store, a push or
a copy-out through it (`ir/read_only.hero`). The reasoning, and what the sitting's three blind
arms measured, is the sitting's own file,
`docs/panel/217-a-read-only-lend-is-lent-on-a-parameter-the-callers-place-read-and-never-written-refused-beside-an-at-of-that-place-and-past-a-variadic-prototype.md`.

**Why this was added.** Value semantics (4.10) forced the parser to invent a `Step` record just to
thread a position through recursive descent — seven lines of struct plus `step.pos` scattered
everywhere, and forgetting to propagate `pos` was a *silent* bug. With `@` parameters, the four
parser functions return `Expr?` directly. This was the biggest cleanup in the review.

**Why `@` and not the keyword `mut`.** The design had two markers for one notion: `@` for local
mutation and `mut` for parameters. Unifying them gives one symbol with **one meaning in three
positions** — in the signature it declares an in-out parameter, at the call site it warns the
argument will change, as an operator it binds a cell. ~30 tokens of spec saved, one concept instead
of two.

**UFCS does not apply when the first parameter is `@`.** `l.advance()` would hide the mutation,
which is the only thing `@` exists to make visible. Always `advance(@l)`, prefix.

**Copy-out happens always**, including on early `return` and on `?` propagation. This was
undefined, and undefined means the model will invent something.

**Two `@` arguments of one call may not reach one value** (panel 010; the wording, the repair's tag
and the comparison are panel 110's, and the three examples are re-spelled here because the
document's own reproducers had stopped parsing). `shift(a: @n, b: @n)`,
`shift(a: @p.x, b: @p.x)` and `shift(a: @xs[0], b: @xs[0])` are compile errors —
`error[aliased_mutable_arguments]` — and the diagnostic ships its repair as a **`guess`**: pass a
copy for one of them. The tag is not a downgrade, it is the rule's own argument turned on the fix.
This paragraph said `certain` from 2026-08-04 until 2026-09-04, and panel 110's compiler-engineer
built that repair and ran it: `n: i64 @ 0` / `t: i64 @ n` / `shift(a: @n, b: @t)` prints **1**,
where the unrepaired program prints 10 and a reference reading gives 11. A machine-applicable fix
would therefore pick a **third** answer, and CLAUDE.md §9's harness asks an applied `certain` fix
to compile rather than to mean the same thing, so `--apply` would have turned a 10-program into a
1-program with CI green. A repair that chooses between the readings whose divergence is the whole
reason for the refusal cannot be certain; `d.fixes` is a list of alternatives in this compiler, and
two readings make two guesses. The rule is not a new restriction —
it is the precondition that makes §4.10's "no aliasing exists anywhere" *true*, because two
copy-outs landing on one place is aliasing of the destination. Left legal, the call's meaning would
depend on copy-out order, which nothing specifies: the same program would print 16 under a reference
reading, 15 under left-to-right copy-out and 6 under reverse. Precedent is one-sided — Ada defined
copy-back with arbitrary order for thirty-three years and then made the overlapping call illegal in
Ada 2012 ("known to denote the same object"), because order-dependence "is usually a bug, and in any
case, is not portable"; Swift (SE-0176) and Hylo forbid it on the same copy-in/copy-out model, and no
sourced language specifies the order. Since Heroes has no references, every place has exactly one
root and a place is that root plus its steps, so **comparing places step by step is a complete alias
test** — no dataflow, no borrow checker. **This sentence said *comparing roots* until panel 110, and
the difference is two working programs**: `shift(a: @p.x, b: @p.y)` and `shift(a: @xs[0], b: @xs[1])`
reach disjoint memory, print the right answers, and are clean under `--sanitize` with the record and
the array *shared* — measured, both shapes, and the unshare is why, since the first one takes the
refcount to 1 and the second moves nothing. §12 holds a refusal to a feature's standard, and those
two are the programs a root test makes wrong. So two places are distinct at the first step that is
**decidably** different — two field names, or two indices written as plain decimal digits — and
overlapping otherwise. That keeps the deliberate over-rejection of `f(a: @xs[i], b: @xs[j])` with
variable indices, which is the form this paragraph always named; it is not on the closure list and
the rule can be relaxed later without invalidating any program. The invariant it
buys the backend is worth stating: **`@` parameters never alias**, so a direct-pointer lowering and
`restrict` stay legal. It holds through a function value too, whose type carries each `@` and whose
calls the checker holds to both rules of each one (panel 261's R2: two `@` through a value reaching
one place were accepted until then, measured), and from C, where a callback's type carries no mark
(R4) until the thunk C calls compares the places C hands two marked slots.

**Rejected: sigils on names** (`@total` everywhere, Ruby-style). Every language that uses name
sigils encodes something *permanent* — Ruby's `@x` is scope, Perl's `$x`/`@x`/`%x` is type.
Mutability is precisely the property that *changes* during development, so a name sigil turns a
one-line edit into a twelve-line edit, which is bad for patch-based editing. Also `@total` is
probably 2 tokens where `total` is 1, on every *read*. The deeper point: **a sigil marks the
variable; an operator marks the write** — and it is the write that matters. Reads of a mutable are
harmless; writes are what make behaviour order-dependent. `$` for constants was also rejected:
marking the *default* is anti-economy, and `$` means "variable" in shell/PHP/Perl (misread).
Constants use `SCREAMING_CASE` by convention — free, universal, zero spec.

### 4.9 Records, arrays, maps, calls

```
p = Point(x: 3, y: 4)
print(p.x)
```

**Field names are always mandatory at construction.** `Point(3, 4)` does not exist. Rationale: this
eliminates argument inversion at the point where it is most likely. Note this also means record
construction *is* a call with named arguments — no separate literal syntax, one fewer rule. (This is
why the `Point{...}` brace form was dropped: braces disappeared from the language entirely as
delimiters.)

No methods (UFCS covers it), no inheritance, no private fields, no default values.

```
xs = [3, 1, 4, 1, 5]
m = { "mario": 30, "anna": 25 }
```

- **Indices from 0.** Do not do 1-based indexing: with a C FFI, every boundary becomes a silent
  off-by-one. This is the one Lua inheritance that would genuinely cost.
- **Out-of-bounds index aborts** with a message; it does not read arbitrary memory.
- **Map access returns `V?`**, always. A missing key cannot pass unnoticed.
- `has(m, k)` is **struck** (panel 026, −17 measured): map access returns `V?` always, so
  `has(m, k)` and `!m[k].is_err()` are two spellings of one predicate. The parenthetical that
  used to justify it — "its absence forced a sentinel-value hack" — was retired by the bullet
  above it, which is the shape of a reason outliving the thing it argued against.

  **CORRECTED 2026-09-17 (defect 055, panel 160's compiler-engineer), and the row above is the
  shape this one just took.** The reason held for every map until panel 160 refused `.is_err()`
  on a value whose payload is itself fallible. On a `{K: V?}` the second spelling is now a
  compile error, so there are not two spellings of one predicate there — there is one, and it is
  `match`. Measured: `if m[k].is_err()` on a `{str: i64?}` was `check` 0 and answered *was the
  key there* while reading as *did the stored value fail*, which is why it is refused; the
  presence question on such a map now costs a `match` with two arms. **The struck row stands and
  its reason narrows**: `has(m, k)` is redundant wherever `V` is not fallible, which is every map
  in this repository today, and where `V` is fallible the question has no one-line spelling at
  all. Whether it should get one is panel 160's own open question — the historian found that Go
  named it `v, ok` and Kotlin `containsKey`, both as ADDITIONS beside a form that still compiled,
  and predicted the request arrives before the next tag.
- **The order of `keys(m)` is unspecified; a program that needs an order sorts** (panel 026,
  replacing panel 006's insertion-order guarantee of 2026-08-03). The guarantee is not
  weakened, it is **withdrawn as false**: `HeroMapHeader` has no order field, so arrival is
  **not stored** and no iteration strategy can recover it — and `cap` derives from a literal's
  duplicate-inclusive pair count, so two `==`-equal maps written differently iterate
  differently (measured: `{"a":1,"b":2,"c":3}` iterates `b a c` at cap 8, and the same map with
  a duplicated first key iterates `b c a` at cap 16). "Iteration order is a function of the
  contents" was false as implemented from the day the map shipped.
  Panel 006's argument for guaranteeing it was sound and is answered rather than overruled: it
  feared *unspecified* order because a model's silent default is insertion order (the
  Python-3.7/ES2015 prior) and Go's randomization is the recorded disaster. That hazard needs a
  reader who iterates a map **directly**. There is no such form: iteration is `keys(m) -> [K]`
  composed with the `for` and `sort` that already exist (CLAUDE.md §10 — nothing, when two
  invocations compose to it), so the only order a program could rely on was one it sorted. The
  fixed seed stays, because determinism *across runs* is still a fixpoint requirement.
  **Turned on 2026-10-30** by panel 232's R12, the author's choice inside its ratification, and
  feature 2274: a map keeps its keys in the order they were first written, `keys(m)` gives that
  order on every run and every release, and a program may rely on it; a key written again keeps
  its place, and any other order is still one the program sorts.
  Port note, and it now cuts the other way: the bootstrap leans on `BTreeMap`'s sorted order
  wherever a walk reaches something a test or a reader can see. Every such walk carries
  `// ORDER:` at the write site — the marker names the sort key and what observes the order —
  and the inventory is `grep -rn "ORDER:" compiler/` — the marker lost its `//` with the port and the
  tree it lives in changed at the archive (panel 086 R4). **The repointing is not the whole story and
  the numbers are the reason**: measured 2026-08-19 by two seats independently, `# ORDER:` marks
  **5 files / 6 occurrences** in `compiler/` against **10 files / 13** in the bootstrap, and four
  marks there — `heroes/src/ir/print.rs` in the Rust bootstrap at `m-bootstrap-archive`, `emit/{descriptor_set,typedefs_generated,typedefs}.rs` — have no
  marked counterpart in the port. So the live inventory under-reports until those are marked, which
  is `SCHEDULED.md`'s item rather than a sentence's problem. Kept out of prose deliberately: this
  note once said *"exactly one place, `heroes/src/types/holes.rs` in the Rust bootstrap at `m-bootstrap-archive`"*, and the tree had moved (the sweep of
  2026-08-15 found thirteen; panel 065). The port owes each mark an explicit `sort`, and a
  missing one breaks two different nets: a walk into the emitted C breaks the
  M-selfhost-fixpoint diff at its first seam — the Rust bootstrap iterates sorted, a Heroes map
  iterates in fixed-seed hash order, two deterministic orders that are different functions of
  the same data — while a walk into diagnostic or `--dump` text breaks the golden diff only
  once the harness runs under the ported binary, which is the net M-selfhost-port already
  promises.
- Multi-line literals separate by **newline**, not comma. Single-line literals use commas. The
  canonical formatter picks based on length, so the model never chooses.

**Named arguments become mandatory when two parameters in a signature share a type:**

```
function copy(from: str, to: str) -> bool
function save(id: i64, name: str) -> bool

copy(from: "/tmp/x", to: "/tmp/y")    # mandatory
save(42, "mario")                      # free: i64 and str can't be confused
```

**Rationale, and this is the most original construct in the language.** One of the most classic LLM
errors is swapping two same-typed arguments — an error that produces *no* compile error because the
types match, and a silent disaster at runtime. This rule **spends tokens exactly and only where the
errors occur.** It is not general verbosity, it is targeted verbosity, with zero cost where the type
system already protects. ~50 lines in the type checker.

The criterion is "two parameters with the same type *in the signature*", not "adjacent" — swapping
the first and third is just as plausible. And it applies to *declared* types, not to types after
monomorphisation, otherwise a generic function's call convention would change depending on whether
its type parameters collapse.

**And the rule reaches a function TYPE, since defect 026** (panel 128 priced it and scheduled it,
panel 129 judged it built). A call made through a function *value* has no declaration at the call
site to read names from, so the names live in the type: a function type names the parameters that
share a type with another, `(function(from: str, to: str) -> ())`, and names no others — the same
positions §4.9 owes a label at, and no more. A call through such a value is named exactly as a call
to a declaration is.

**The names are part of the type's identity.** `(function(a: i64, b: i64) -> i64)` and
`(function(b: i64, a: i64) -> i64)` are two types, and that is what stops a second annotation from
laundering a swap by renaming the positions of the function it was given: a type that merely carried
names would let the call site obey the annotation while the callee obeyed itself. Two consequences
are stated rather than hidden. Two functions that agree on everything but the spelling of their
same-typed parameters are two types, so they cannot share one array of function values — and a call
through such an array would have no answer to which names it uses. And a parameter a declaration
calls `_` contributes NO name, which is what `_` means at every other site in the language, so it
fits whatever the expected type calls that position; ignoring an argument is what a C callback does
for a living (panel 129's ffi seat, on zlib's `free_func`).

The criterion above is unchanged, and that is what keeps `fold`'s `(function(B, A) -> B)` outside
the same-typed rule: two letters are two types *in the signature*, however a call instantiates them.

**AMENDED 2026-09-11, hours later, at M-named-callbacks, by author instruction.** *And names no
others*, three paragraphs up, was true for those hours and is not any more. A name is allowed at any
position now, because `fold`'s callback has two DISTINCT letters and still has to say which of them
is the accumulator: under the old rule the type could not, and a program that read the two the other
way round compiled and printed `cba` where it meant `abc`, at exit 0. What a name at such a position
buys is checked in the generic path, which is where a call site cannot reach — **the names of the
function handed over must AGREE with the type's names for those positions**, and a disagreement is
`error[callback_name]`.

**That is a naming mandate and not a detector, and it is written here as one.** A function WHOSE OWN
TWO PARAMETERS SHARE A TYPE names them what the callback type names them. The scope is that clause
and not a word less: a function whose two are different types puts no names in its type at all, by
the paragraph three above this one, so `tally(item: str, acc: i64)` handed to
`(function(acc: B, item: A) -> B)` has its names fully inverted against the type and runs at exit 0.
Panel 130's spec-warden found that against this compiler after refusing to write the unscoped
sentence, and it is written here rather than left for a reader to discover. The cheaper reading — fire only where the
callee reused the type's own word for ANOTHER position, which is panel 127's `elsewhere` test
applied to a value — was measured against the seven callbacks this repository hands to `fold`, each
transposed: it caught **2 of 7**, because five of them use their authors' own vocabulary, `a` and
`b`, `so_far` and `one`, `total` and `i`. Agreement catches **7 of 7** and cost six programs one
rename each. The author took it over the sitting's own recommendation with both numbers in front of
them.

**What is still not reached, and it is named rather than implied**: a user's OWN generic
higher-order function whose callback type names nothing is unchecked, exactly as `fold` was before
it named its two. The library closes its own; the language does not close everybody's.

No default parameter values, no overloading, no user variadics. The one variadic-looking form is
`print`, and it is **compiler-known, not a function value** (panel 006, decided 2026-08-03): a
comma-separated list of `str`/`i64`/`f64`/`bool` values, each rendered by its canonical `to_str`,
no separator between values, exactly one trailing newline. This was bought by trading away string
interpolation (Part 7 item 7); Pascal's `WriteLn` is the fifty-year precedent.

**Canonical `f64` rendering** (fixed at M-strings-ownership, panel 021). Deterministic, locale-independent, and
**round-trip-exact — never "shortest"**: the algorithm is `snprintf("%.*g")` at increasing
precision until `strtod` reads back the same bits, starting at 1 for a subnormal and at `DBL_DIG`
otherwise, which is what gnulib's `ftoastr` ships. It is not the shortest decimal, and the
distinction is not pedantic: 2^89 renders `6.1897001964269014e+26`, which round-trips where the
shortest is `6.189700196426902e+26` (defect 2270: until 2026-10-29 this sentence gave `5e-324`, which
the subnormal branch prints as `5e-324`), and Java
shipped `1.9999999999999998E23` for eighteen years before Schubfach. A value with no fractional
part still prints a point (`1.0`, not `1`) — under `1`, `print(price * to_f64(count))` and
`print(5 * 2)` emit identical bytes, so an accidental `i64`→`f64` drift would stay green in every
golden, which is exactly what §4.3's no-implicit-conversions rule exists to prevent. Lua made the
same choice when it gained a second numeric type; Rust prints `1` from `Display` and needed `Debug`
to recover the distinction.

**Locale is removed structurally, not promised away.** The render runs inside
`uselocale()` with a lazily-created `newlocale(…, "C", …)`, which covers `snprintf` **and**
`strtod` in one window. "The runtime never calls `setlocale`" was measured worthless: under
`de_DE.UTF-8` the ladder emits the malformed `0,1.0` — the decimal-point rider finds no `.` and
appends one — and the round-trip check cannot see it, because `strtod` reads the same locale and is
wrong consistently. PEP 331 is the shape of the hazard: CPython never called `setlocale`, GTK+ did,
CPython broke anyway. Rust, Go, Python-since-2.4 and C++17's `<charconv>` all removed the
dependency rather than promising.

### 4.10 Value semantics and copy-on-write

**Every value behaves as a copy.** Records, arrays, maps, everything. `b = a` means `b` is
independent of `a`.

The previous design had records copying and arrays/maps sharing — two rules, and the second opened
the door to *aliasing*, where two names refer to one datum and mutating one changes the other at a
distance. For an LLM reading locally that is invisible: `f(xs)` might modify `xs` and you cannot tell
from the line.

Implementation: **copy only on mutation, and only if someone else is looking.** Before mutating an
array, if the refcount is greater than one, copy; otherwise mutate in place. This is copy-on-write,
Swift's choice, and it is a condition to check in the mutation primitives — not a new mechanism,
since refcounting already exists.

**Three gifts follow:**

1. **Aliasing does not exist.** No function can modify the caller's data. Every function is, from
   outside, a box that takes values and returns values. Locality becomes total.
2. **Reference cycles become impossible, so refcounting no longer leaks.** The argument, in its
   published form (Racordon, Shabalin, Zheng, Abrahams, Saeta, *Native Implementation of Mutable
   Value Semantics*, ICOOOLPS '21): **references cannot be stored in variables or object fields,
   hence all values form disjoint topological trees**, whose roots are the program's bindings. Note
   that this is a statement about what a field may *hold* — not, as panel 022's proposal first put
   it, about a copy being finite, which is an argument about copying and does not constrain the heap
   graph. The earlier accepted compromise ("refcounting leaks cycles") **disappears**: memory
   management becomes complete and correct with no cycle collector and no GC. Swift has shipped
   twelve years this way (reference counting applies to *classes*; `weak`/`unowned` exist for them
   alone), and Nim's ORC is gated on `canFormAcycle` with closures as its documented motivating
   case. Two exceptions, named rather than discovered later: §4.19's `ptr`/`cstr` sits outside the
   guarantee, and a *stored* closure would end it silently — which is one more reason CLAUDE.md §5
   forbids one. One departure recorded: the paper forbids recursive type definitions outright, where
   Heroes carries finiteness through `[T]`.
3. **A borrow checker becomes unnecessary.** Not "deferred", not "too expensive": with no aliasing
   there is nothing to check. This is the thesis of the **Hylo/Val** language — memory safety without
   Rust's complexity. Related historical note: this is also the restriction **Cyclone** used
   (references only as function parameters, never in structs or return types) to eliminate lifetime
   annotations.

Price, declared: mutating a shared array copies it, O(n). Performance is not a goal, and in exchange
there is one rule instead of two.

**Why this is not a naive choice.** Value semantics reads as amateurish to anyone whose model of a
"real" language comes from C++, Java or Rust: no references, no graphs, copies everywhere. The
opposite is the case, and it is recorded here rather than left implicit because an implementer who
believes this is a beginner's mistake will keep trying to fix it. The lineage is in the appendix —
APL and its descendants, R and MATLAB, Erlang, Swift, Hylo — and the load-bearing inference from it
is one sentence: **sixty years of production array languages establish that the value model is not
what makes a language slow**, and the one language that industrialised it is slowed instead by the
half of itself that Heroes declines.

**The alternatives, and what each would have cost.** This table exists so that §4.10 is not
relitigated every milestone:

| Alternative | Why not |
|---|---|
| Reference counting with shared references | cycles become possible, so it needs a cycle collector or `weak` — *plus* the aliasing this design exists to remove. The trap Swift fell into via `class` |
| ARC / ORC (Swift, Nim) | as above, plus a compiler pass for ownership optimisation; ORC additionally needs a cycle collector for its `ref` types |
| Tracing garbage collection | a runtime we cannot write, cannot spell out in the spec, and cannot cheaply hand across an FFI boundary. Contradicts §1.11 directly: a GC'd heap is hostile to C interop |
| Borrow checker | already in Part 6 — its whole job is making aliasing safe, and there is no aliasing. The cost avoided is the largest single one in this document: lifetimes in the surface syntax, in the spec, and in every error message |
| Manual allocators (Zig) | correct and honest, but it puts an allocation decision in every signature — spec tokens, and a whole class of plausible LLM error |
| C++ RAII with references | manual lifetime reasoning, and the aliasing question returns to every signature |

**What it buys, plainly.** No garbage collector to write. No cycle collector. No `weak`/`unowned`. No
borrow checker, no lifetimes, no ownership annotations. No aliasing, so no data race becomes
*expressible* once concurrency arrives (Part 7.13). And a counter whose only job is deciding when to
copy, which can stay **non-atomic** for as long as no counted value crosses a thread — a constraint
Part 7.13 records, not a property this section already holds. (The absence of `null` is *not* on this
list: it comes from §4.6 making absence a variant, and crediting it here would inflate the claim.)

**What it costs, equally plainly.** O(n) mutation of genuinely shared data. No linked structures and
no general graphs *in the language* — they go through arena-plus-indices, which is also the
discipline the bootstrap compiler itself is written in (§3.4). No shared-mutable-state patterns:
observers, caches, pools, global registries. No high-performance data structure written in Heroes
itself. The honest summary: **Heroes is strong at transforming data and awkward at interlinking
data.** Performance is an explicit non-goal (Part 2) and the target programs are compilers, parsers
and data transformation, so this is the right side of the trade — but it *is* a trade, and an
implementer should not be surprised by it.

**Consequence for recursive types.** A tree is expressed as:

```
variant Expr
    num
        v: i64
    sum
        children: [Expr]
```

This works because an array is a pointer, so `Expr` has finite size. **No `Box` type is needed, no
pointers in the language: the array is the only indirection**, and it suffices for trees and ASTs.
One case remains awkward — a node with exactly one child needs a one-element array. This is the last
rough edge of the data model and it is left visible rather than patched.

**Known performance consequence to plan for:** `s + t` copies, so building compiler output by
successive concatenation is O(n²). Not a concern in principle, but on a hundred thousand lines of
generated C it becomes real waiting. Provide `join([str]) -> str` or a small `Builder`.

**And the remedy is incomplete as it stands — corrected here rather than left to be discovered
(panel 037).** `join`'s argument is a `[str]`, and `[str]` is built with `push`, which allocates a
fresh array and copies every element: **the array is O(n²) too, so `join` is reached through exactly
the cost it was funded to remove.** Measured 2026-08-12: 50 000 pushes 2.0 s, 100 000 pushes 7.8 s,
1 000 000 pushes 806 s. Two judges found this independently and from opposite directions, and it had
been written down wrong here and in Part 8 wart 8 since the sentence was first drafted.

The answer that works today, measured, needs no language change: **accumulate in chunks.** Keep a
short `[str]` per declaration, push the joined chunk into an outer `[[str]]`, and join once at the
end — 527 000 output lines cost 0.5 s that way against 403 s in one flat array. What does *not* work
is making `push` append in place when the refcount is 1: panel 037 implemented it and the gate never
fires (the ownership pass's own slot makes the count 2 at every accumulator push), and where it does
fire it grows an array nested inside another one behind its holder's back, with every instrument in
this project reporting success. The sound form is a **place store** — `p @ push(p, v)` recognised at
lowering, uniqueness taken from the place rather than guessed from a count — and it waits for
M-selfhost-probe to measure whether anything needs it.

**Landed 2026-08-24** (author decision closing panels 037/088; the probe had
closed without the measurement, docs/measurements/012 finally took it):
`compiler/ir/place_store.hero` rewrites the bare-place pattern between mono
and own, `hero_array_push_owned(**slot, value)` grows on a true refcount of 1
with doubling, and the accumulator paragraph above stays as the record of why
the count had to come from the place. What honest counts exposed on the way —
a borrowed load outliving an `@` call on its own root, alive for eleven
milestones only because rule 5's synthetic slots held every accumulator at
refcount 2 — is repaired in the ownership pass (`load_survives_write`) and
recorded in docs/measurements/013. Chunked accumulation stays correct and
stays cheap; it is simply no longer the only linear shape.

This is the one place where copy-on-write elegance presents a bill.

### 4.11 UFCS

`x.f(y)` is sugar for `f(x, y)`. There are no methods.

```
xs.filter(is_open).map(price_of).fold(0, plus)
```

The resolver, on seeing a dot, first looks for a field; failing that, looks for a free function of
that name and passes the receiver as the first argument. ~30 lines.

**This was cut and then restored**, which is worth recording. It was cut as "the language's only
deliberate duplication" — `f(x)` and `x.f()` do the same thing. It was restored because the
resulting code contained:

```
fold(map(filter(as, is_open), price_of), 0, plus)
```

which reads inside-out, and because constructing correct three-level nesting is *more*
error-prone for a model than chaining. A misplaced `)` is a compile error, but it still costs a
round-trip. The deciding argument: **UFCS has no semantic content.** It is a mechanical rewrite —
one line of spec, thirty of code, pure sugar the core never sees.

**Rejected: pipeline `|>`.** `|>` is a rare sequence so it probably tokenises as 2–3 tokens (the
saving eats itself), and it appears only in F#, Elixir and Elm so the transfer is weak. Dot-chaining
achieves the same effect, tokenises better (`.` is everywhere), and is familiar to everyone.

**Rejected: space application (`f x y`).** This would save 2–3 tokens per call, and calls are the
most frequent construct in a program — the largest remaining saving available. Rejected on locality:
in `f x y` you cannot tell from the line whether `f` is a function of two arguments, or three
variables in sequence, or `f` applied to one composite argument. The meaning depends on `f`'s arity,
which lives **elsewhere**. It would be the only place in the language reintroducing non-locality.
Nesting requires parens anyway (`f (g x) y`), so the saving evaporates in non-trivial cases, and it
breaks chaining. Call parens are the perfect case of punctuation that **earns its cost**: they make
arity locally visible.

**Rejected: omitting `()` on zero-argument calls.** `xs.len` would work fine in v1, since there are
no first-class function values yet, so there is no ambiguity. Rejected anyway because closures are
*deferred, not rejected* — and once functions are values, `xs.len` becomes ambiguous (the call, or
the reference?), leaving three bad options: break all existing code, add a second notation, or give
up closures forever. This is a "decide now" case: **loosening a constraint later is compatible,
tightening is not.** Eight tokens out of five hundred doesn't buy the right to block a future
feature.

### 4.12 Generics

**Functions only, no constraints, always inferred, implemented by monomorphisation.**

```
function map<A, B>(xs: [A], f: (function(A) -> B)) -> [B]
    out: [B] @ []
    for x in xs
        out @ out.push(f(x))
    return out
```

**Rationale, and this is the most counter-intuitive finding of the review: generics make the
compiler *smaller*.** The usual argument against them is implementation cost. Here the opposite
holds, because `[T]`, `{K: V}` and `T?` are *already generic* — the type checker already handles type
constructors and substitution, so the machinery exists. And without user generics, every useful
container function must be **compiler magic**: `map`, `filter`, `fold`, `find`, `sort`, `sum`, `any`
— seven special cases in the type checker, each with hand-written rules. With generics they become
**library code written in the language itself**, testable with `test` blocks like everything else.

Rules that keep the cost low:

- **No constraints.** No `where`, no bounds. If an operation on `T` is needed, pass it as a
  parameter. This is the line that separates cheap generics from expensive ones: simple generics
  (`Stack<T>`, `[T]`, `Option<T>`) are perfectly comprehensible to an LLM; advanced ones (multiple
  constraints, variance, associated types, higher-kinded) are a leading error source *and* 90% of the
  implementation cost. Cut exactly on that line.
- **Always inferred at the use site.** Write `map(nums, plus)`, never `map<i64,i64>(nums, plus)`.
  The token cost of generics is at use sites, so pay nothing there. And because there are no
  constraints, inference is trivial — look at argument types, deduce `T`. *And when no argument
  carries `T` (panel 105, ratified 2026-09-03): at the type the context asks for — the binding's
  annotation, the declared result a `return` or an arm answers to, a callee's parameter — which is
  the expectation the checker already threads to every literal, `[]` and `fail(…)`; and when
  neither does, at the type a generic call or a literal argument gives, a literal's `i64` or `f64`.
  A generic callee's parameter is such a context once its letters are settled (panel 203,
  ratified 2026-10-10): an argument with no type of its own — a literal, `[]`, `{}`, `ok(…)`,
  `fail(…)`, a case, a generic function used as a value, a generic call, an array or map literal
  holding one — waits while the arguments that carry a type settle the callee's letters, then the
  context where a literal it would settle can take it, then the waiting argument whose type owes
  least to a literal's default, then a generic function's name from what is bound so far, and is
  checked against its parameter so substituted; the forms that refuse themselves speak last, so a
  pair's verdict is the same in either order; and the value before the dot of `x.f(…)` is such an
  argument where its form can hold no field. So `first(a: b, b: 255)` and `first(a: 255, b: b)`
  with `b: u8` are both a `u8`, `y: u8 = first(a: 1, b: 2)` is one too, and `[].count()` is
  `count([])`; `xs.fold(0, keep)` over a `[u8]`, `keep<T>(acc: T, item: T)`, is refused, the
  literal settling `fold`'s `B` at `i64` before `keep` speaks. A call that settles a letter by none
  of these is refused at the call (`x = first(a: ok(1), b: ok(2))`); a parameter that appears
  nowhere in the signature is refused at the declaration.* *Amended by panel 203 (2026-10-10),
  reversing panel 105's flat rule for every argument with no type of its own:* from 2026-09-03
  this paragraph said *Flat only: a generic callee's arguments are synthesised, so nothing is
  bound through another generic's parameter*, and spec § 9 carried that clause as *a generic
  function's parameter asks for none* from 2026-10-09 (panel 201 R1) until this sitting took it
  out; until then a literal argument settled its letter at `i64` on its own. **Rust's turbofish
  (`collect::<Vec<i32>>()`) cannot exist in this language**, because there is no syntax to specify
  type arguments manually. That is deliberate: it tokenises terribly, being a very rare sequence.
- **Monomorphisation.** On seeing `map(nums, plus)` with `nums: [i64]`, generate a copy of the
  function with `A := i64`. **This is substitution on the IR, after type checking** — an IR→IR pass
  that runs before the ownership pass and before the emitter, both of which assert that no
  `Ty::Generic` survives. No theory, a few hundred lines.

  *Amended by panel 019 (2026-08-04).* This paragraph used to say "textual substitution on the AST
  before type checking", and M-typed-frontend had already falsified it: the bidirectional checker checks a generic
  body **once, polymorphically**, with `Ty::Generic(i)` in the type table. Substituting first would
  mean checking every instantiation and reporting the same mistake once per instantiation — and it
  has no success story: rustc creates no monomorphised MIR at all (monomorphisation is "the first
  step in the backend"), Swift states there is "no such thing as an instantiation-time error", and
  C++, the language usually described this way, is not textual substitution either — two-phase name
  lookup took MSVC until Visual Studio 2017 15.3 to implement. The order also has a practical edge
  in this compiler: the ownership pass cannot decide whether a `Generic(0)` slot needs a `decref`,
  which is why monomorphisation must precede it and why the invariant is written down rather than
  assumed.
- **Generics on functions only, not on types.** `T?`, `[T]` and `{K:V}` stay built-in.

Historical note: Go shipped without user generics for a decade precisely because the three built-in
containers covered most needs. That covers ~90% of real generic use here too.

### 4.13 Functions as values

There *was* a lie in the pre-018 syntax: `dist2 = function: ...` said "dist2 *is* a function" —
surface says value — while nothing function-shaped could be passed. Panel 018's keyword-first form
retired the lie (`function dist2(…)` claims nothing about value-ness), and the semantic question
underneath it remains this section's, unchanged:

**Functions that capture nothing are values.** A top-level function passed as an argument is just a
pointer — no environment to allocate, no refcounting interaction.

**And one with an `@` or a `lent` parameter is a value of a type that carries the mark**
(panel 261, ratified 2026-11-26; until then such a function was no value, panel 217's R1 and
`error[mutable_parameter_as_value]`, since no function type carried either mode). `(function(@App)
-> ())`, `(function(App lent) -> ())` and `(function(App) -> ())` are three types, a run of marks on
the function type's case, stored empty where every position is by value, so a mark-free type keeps
its key, its id and its C typedef; a call through a value writes `@` where its type does and is
held to both rules of each `@` it takes, as a call by name is to its declaration's. **`lent` fits
where `@` is asked**, read as the `@`, the one widening: a read-only handler stands in a table of
writers with its signature true, which Rust, Swift and Nim refuse (measured by the sitting's
critic) and need not, since there a writer that only reads is legal and here `never_rebound`
refuses it. A literal's elements, an `if`'s branches and a `match`'s arms take the type each of
them fits, in any order. A function of an `extern` group whose parameter is `@`, or a record
`lent`, stays no value (R5): those marks are C's, beside words no function type carries. **Nor is one
that says such a word** (defect 3421, 2026-12-24, R5's reason asked of the words it names):
`consumes`, `transfers` or `retains` on a parameter, `acquires`, `retains` or `borrows` on the
result, or the function an `owned` names, since a call through the value skipped what the call by
name does, a double free at exit 0 among what was run; but as an argument of a C function's call
the name stands, C calling it there. One whose result is `owned` is no value even there, its
`str?` fitting no type C calls. A thread
body takes neither mark (R6), and a callback C calls carries none (R4) until its thunk carries
the duties the sitting named. Measured the day it landed: `fs = [bump, peek]` with `function
bump(@a: App, x: i64) -> i64` and `function peek(a: App lent, x: i64) -> i64` checks in either
order and its calls write `@`.

```
function plus(a: i64, b: i64) -> i64
    return a + b

total = values.fold(0, plus)
```

Function type syntax: `(function(A, B) -> C)`, **parens mandatory**, and the marker is the same word
that declares a function — one word, one meaning, everywhere (panel 013, 2026-08-04: `fn` is a
reserved-word error under §4.17, and spelling it inside a type made that error's `certain` fix wrong
in the one position where the word was required). The parameter list mirrors a signature's: two
parameters are `(function(i64, i64) -> bool)`, none is `(function() -> C)`. Honest note on why the
parens: having removed parens
from declarations, `f: fn A -> B -> [B]` would be ambiguous. This is the second price of dropping
parens (the first being the four-line inline `if`), and it is left visible rather than papered over.

**Closures are deferred to v1.5**, and here is a finding worth acting on: **with value semantics,
closures are much easier than usual.** Capture is by copy, so a closure is just a record holding the
captured values plus a function pointer — no shared cells, no lifetime problems, no refcount
interaction. The cost we feared was the cost of closures *with* aliasing. Still ~150 lines and ~60
spec tokens, and the code works without them, so: **first thing after the first running program.**

**Every number in the paragraph above is false, and closures are refused rather than deferred**
(panel 119, 2026-09-08, `docs/panel/119-the-warning-that-does-not-fit.md`; the row is in Part 6 and
the reasoning is under Part 6's table). The paragraph is left standing because it is what the
project believed on 2026-08-04 and the correction is worth more beside it than in place of it.
Measured on the day the sitting ran, none of it estimated. **~150 lines** is **282
exhaustive-match arms in 74 of 190 modules** — the compiler was made to count them rather than
read them — with a floor of 197 widened lines plus 86 real arms, five DECIDED file ceilings
breached, and no legal home for the parser, a module of its own giving `error[module_cycle]`.
**~60 spec tokens** is **+118** on one draft and **+141** on a second, independent one, against
**70** free; the estimate is right only for a sentence that states no rule. And **"no refcount
interaction"** is false: `compiler/check/counted.hero:91` answers `false` for `.function_ty`, so a
captured `str` is a leak, and `runtime/parts/desc.c` gives `hero_desc_func` a bare-assignment copy
and `hero_drop_nothing` — written on the premise that v1 has no closures, which is exactly the
premise a closure removes. **The sentence two paragraphs above this one is a different claim and is
still true**: a top-level function captures nothing, so it really is just a pointer.

Note the price being paid meanwhile: every example program needs a handful of named one-line
functions (`double`, `plus`, `is_even`, `price_of`) purely to pass them around. Those same functions
are the ones where the entity form is most disproportionate (see Part 7), which makes this the
strongest single argument for pulling closures forward.

### 4.14 Operators

```
arithmetic     + - * / %
comparison     == != < <= > >=
boolean        && || !
fallible       ?  .must()  .default(v)  .is_err()
```

Precedence, strongest first: call and `.` → unary `-` `!` → `* / %` → `+ -` → comparisons → `&&` →
`||`.

**`&&` and `||`, not `&` and `|` — this is a correction, and it is the most important finding of the
final review.** An earlier draft gave `&`/`|` to booleans on the grounds that "there are no bitwise
operators". But bitwise operators are **exactly** what is needed both for low-level work and for the
web: binary format parsing, network protocols, masks, flags, UTF-8 encoding, hashing. If `&` and `|`
are occupied by booleans that territory is closed forever, or you pay an awkward notation
(`x.bit_and(0xFF)`) precisely in the code that uses it most.

So: **`&&` `||` `!` for booleans; `&` `|` `^` `<<` `>>` `~` for bits.** This is the
C/Go/Rust/Java/JS convention — "the usual characters", done precisely. Costs one character per
operator and closes nothing.

**Reserved-but-unimplemented until 2026-08-12, when they became real** (author decision in
`/decide`; the record is `docs/panel/040`, a retro-record sitting). The deferral was not wrong when
it was made and it stopped being right the day the FFI arrived: with no `|`, a flag union had to be
written `FLAG_A + FLAG_B`, which is correct only while the bits are disjoint and **silently wrong**
otherwise — measured, `O_RDWR|O_ACCMODE` is 3 where `+` gives 5, and `S_IRWXU|S_IRUSR` is 448 where
`+` gives 704. Panel 039 found it from two directions in one sitting: the llm-ergonomist wrote the
`+` form from the spec alone and flagged its own premise, and the ffi-pragmatist compiled the
overlapping case. Four decisions came with the implementation, each of which is a rule rather than a
detail:

- **`i64` only.** A float's bits are not its value, and `bool` is excluded for this section's own
  reason — one of `&&`/`&` short-circuits and the other does not, so admitting both on `bool` would
  invite the reader to believe they are one operator.
- **`&` binds tighter than `==`**, which is where C's table is on record as wrong (`x & 1 == 0`
  means `x & (1 == 0)` in C). Each of the six gets its own precedence level, so
  `a | b ^ c & d` groups as it does in every language that copied C without copying that.
- **`1 << 63` is `INT64_MIN`, not an abort.** The shift is done on the unsigned bit pattern and cast
  back — defined for every input, where C leaves a signed left shift into the sign bit undefined.
  Without the sign bit reachable, a mask set cannot name its own top flag, which is the whole use.
- **A shift count outside `0..63` aborts**, because C6.5.7p3 makes it undefined and CLAUDE.md §7
  admits no C UB. `>>` is arithmetic, written explicitly rather than relying on C's
  implementation-defined choice.

`|` now carries two meanings — the match-pattern join (§4.7) and bitwise or — disambiguated by
position, exactly as `-` is unary minus and subtraction. That dual life cost one silent defect on
the day it arrived: a literal pattern was parsed with the full expression parser, so
`1 | 2 => "small"` became the expression `3` and matched nothing. The premise that made the old code
safe — *no binary operator can follow a literal in pattern position* — had never been written down,
which is §4.15's rule about premises paying for itself again.

`&&` and `||` short-circuit and accept only `bool`. There is **no truthiness**, so `&&` on a
non-bool, or `!` on a non-bool, is a compile error. No operator overloading. No ternary operator
(`if` is an expression).

**A non-`()` expression in statement position is a compile error (panel 003, decided
2026-08-03).** `xs.push(4)` as a statement compiles and silently does nothing useful — `push` is
*pure* under value semantics (§4.10), so the result vanishes: a plausible silent error in exactly
the class this language exists to kill, and the highest-frequency LLM habit error under value
semantics. The diagnostic dictates the fix (`_ = expr` to discard intentionally, or use the
value) and the fix is `certain`, i.e. machine-applicable (§4.17). Zero keywords; subsumes Nim's
`discard`; `_ = e` lowers to C's free `(void)e;`. The check is a type judgment — statement
position expects `()` in ⇐ mode, sharing panel 002's machinery. `extern` calls get **no
relaxation**: an ignored C return code is C's own classic silent bug (§1.11); if real bindings
ever push the `_ =` rate past ~25% of call statements, the valve is a per-`extern` annotation in
§4.19's vocabulary, never a blanket exemption.

**Arithmetic edge cases, all of which must be specified because unspecified means the model
invents:**

- **Integer overflow aborts.** It does not wrap. Loud failure.
- **Division by zero aborts.** Integer division truncates.
- **Out-of-bounds index aborts.**

### 4.15 Layout, formatting, lexing

- **Significant indentation, no braces.** The author's aesthetic preference, and it is defensible:
  the tokeniser compresses leading runs of spaces, so the net difference versus braces is about one
  token per block — roughly 3% of a file.
- **Rigid indentation, which is the mitigation that makes this safe:**
  - **Spaces only. A tab is a compile error**, not an interpretation.
  - **Exactly 4 spaces per level.** Five spaces is not "slightly crooked", it is an error.
  - A dedent must correspond exactly to one open level. No creative alignment.
  This turns the whole family of "nearly right" indentation errors into compilation failures.
- **The residual risk, stated honestly:** this case is unrecoverable —
  ```
  if x > 0
      a()
  b()          # meant to be inside the if
  ```
  Valid, different, no error. With braces this cannot happen, because indentation is then merely
  *decoration* and the canonical formatter can repair it, whereas here the structural information is
  gone. This is the one accepted silent-error case in the language. It is bounded, and it is
  mitigated by the fact that LLMs are extremely well trained on Python's indentation, and that for a
  new language the model will rewrite whole functions rather than patching three lines.
- **No semicolons.** The lexer inserts a terminator when a line ends with an identifier, a literal
  (including `true`/`false`, and string/char literals when they land), `return`, `break`,
  `continue`, `???`, postfix `?`, `)`, `]`, or `}` — Go's rule, faithfully this time: Go's own list
  carries `break`/`continue` and the postfix operators, and the original transcription dropped
  them. `fallthrough` is omitted deliberately (no such keyword). One departure from Go on record:
  its `++`/`--` are statements while Heroes' `?` is an expression — safe only because §4.14's
  statement-position rule makes a stranded continuation a loud error. ~20 lines. (Panel 007.)
- **Continuation lines: inside brackets only.** Within `(` `[` `{`, leading whitespace is not
  structural — no indent/dedent tokens are emitted, so multi-line calls, signatures and literals
  indent freely (Python's discipline; §4.9's newline-separated literals rely on terminators, which
  are inserted unchanged everywhere, brackets included). At bracket depth zero every line's
  indentation is structural: a long expression is broken inside parentheses or not at all. An
  unclosed opener is a compile error, reported at the opener. Its reach ends at the end of the
  file, or earlier at the first line inside the brackets whose first word no bracket holds in a
  program that compiles (a declaration's first word or a statement's, `if`, `match`, `function`
  before a name, and none of them before a `:`) at a margin no deeper than the statement the
  brackets opened in, strictly shallower for `else`, or, inside a `(`, at a line that opens with
  a name after a line that kept its NEWLINE: there the lexer names every opener still open and
  lays the line out as what it begins. Without that, one missing `)` would silently swallow the
  rest of the file's layout, or pair with a stray closer below and never be named. (Panel 183
  R1, R2 and R4, ratified 2026-09-30.)
  Trailing-operator continuation at depth zero (Nim's rule) was considered and deferred: it enters
  only if the measurement baseline shows models actually produce that break shape. (Panel 007,
  predictions on record.)
- **Outside brackets a line ends its statement, in both directions** (panel 181, ratified
  2026-09-28), the ruling of the bullet above made true where the compiler had not: until that
  sitting a line that planted no terminator ran on into the next at the same margin (defect 116),
  the consequence of Go's ender list with nothing to refuse it. A depth-zero line whose last token
  cannot end a statement, and a depth-zero line that begins with a token that can only go on with
  the line above (a binary operator, a `-` set apart from its operand by panel 180's criterion,
  `?`, `::`), at the statement's margin or after a block that has just closed, are one mistake,
  refused by one diagnostic at the line break, `continuation_outside_brackets`. The lexer emits it
  (`compiler/lex/open_line.hero`) and hands the parser the one line the author broke, so nothing
  downstream moves, and `check --permissive`, where the code is a thesis rule, reads the join.
  Three block heads are not continuations: `else` and `=>` before a deeper line open their bodies,
  and `:` before one keeps the parser's `trailing_colon`. A line that begins with a declaration or
  statement keyword, or one that binds or mutates, ends the line above, and the parser says what
  that line lacks. A line that begins with `(`, `[` or `.` begins a statement of its own, after a
  line end and after a block alike, where the parser's suffix loop stops at every suffix (defect
  119): the sitting listed `(` and `[` among the continuations, and its landing narrowed that on a
  census, since both begin a `Primary` and `(x) @ a` is a line of the language. An `error` token
  ends a depth-zero line, so a malformed token never hides the next line's mistake. The fix writes
  the statement on one line: `certain` where the next line cannot stand alone, a `guess` where it
  could (a call, a binding, a control form, a hole), after a shallower line and after a block, and
  none with a comment between; the parser offers the expression wrapped in parentheses as a second
  `guess`. Terminators are still inserted unchanged everywhere, the refusal beside them, and the
  deferral of Nim's rule above stands as written.
- **A break before a token inside brackets**, which nothing ruled until panel 180. The terminator
  above is planted inside brackets too, so a line there that ends with a name, a literal, a keyword
  that can end a line, `?`, `???` or a closing bracket keeps its NEWLINE, and what may follow that
  NEWLINE is this rule:
  - **It may stand before every closing bracket and before every `,`** (R1): an index's `]`, every
    type's closer and a function type's `,` included, which until then refused it by accident and
    for no production's sake. In a list a NEWLINE and the `,` after it are one separator, which is
    the direction `fmt`'s own output forces, since it prints a `,` on a line of its own after a
    comment. Any other line goes on below, at any column, so a long expression breaks AFTER an
    operator.
  - **Where a NEWLINE separates two elements of a literal with no `,` (§4.9), the next line may not
    begin with a `-` set apart from its operand** by a space, a comment or a line end
    (`spaced_minus_element`, R2, defect 106). Read as written it is a negative element, so
    `[base * qty` / `- discount]` ran with one element too many where the space says a subtraction
    broken before its operator, which is how PEP 8 and Black break a line. `-1` and `-fee`, the
    spelling `fmt` prints, stay elements, and the one-per-line column of negatives with them; the
    unspaced `[a` / `-b]` stays two elements, its `-` a sign, as Swift reads the same spacing.
    Both readings are `guess` fixes, where both parse. The spec's sentence carries no bracket
    limit, and the same code refuses a line that opens a `match` arm with a `-` set apart from its
    literal, since a NEWLINE separates every arm from the line above: there the fix
    depends on the literal: before a string the `-` signs nothing and the fix deletes it, `certain`;
    before an integer or a character both readings compile, so both fixes are `guess`, as in a list
    (defect 123, 2026-09-28; extended at this sitting's ratification; panel 185).
  - **A token that would have gone on with the line above is refused with the line end named as
    the cause** (`line_end_before_continuation`, R3): a binary operator, `.`, `::`, `?`, `(`, `[`,
    and the `:` or `->` a production writes there. The fix moves the token to the end of the line
    above, which is the program on one line: `certain` where going on is the only reading, `guess`
    in a call's arguments before a token that can also begin one (`-`, `.`, `(`, `[`), where a
    missing `,` is the other reading and writing it is the second fix.
  Refused rather than read on: reading on is the route that sitting vetoed, because a call has no
  NEWLINE separator and `print(f(a` / `-1))` would then print a sum at exit 0 where it was an
  error. (Panel 180, ratified 2026-09-28.)
- **No parens around conditions.** `if x > 3`, not `if (x > 3)`. Zero information, two tokens saved,
  and Go/Rust/Swift already do it, so no familiarity cost.
- **Canonical formatter, mandatory, `gofmt`-style: there is exactly one correct way to write any
  program.** Two purposes: it removes all style decisions from the model (pure spend, no meaning),
  and it makes any textual difference between two versions *semantic*. Implementation: this is the
  pretty printer, which is needed anyway for error messages and `???` output. Write it once, use it
  for both. **The `use` lines are one block in one order** (panel 238, the author's instruction of
  2026-11-08, ratified that day): the bracketed group first, then the program's own, a blank line
  between the two, each group by its path part by part, each part by its bytes, the alias breaking
  a tie, then the order written. A `use` written after a declaration joins the block, since a `use`
  binds its name for the whole file. A comment glued above a `use` moves with it (§4.1's reading of
  a doc), the file's header stays on top, and any other comment in the block rises above it. **The
  compiler follows the same order** (`compiler/use_key.hero`): it walks the modules, binds the names
  and reads the cycles by that key and never by the order written, so a formatted file and its
  source are one program by construction, and the reorder reaches no output but that file's own
  line numbers. Until that sitting the formatter kept source order (*"reordering is where a
  formatter starts deleting the author's remarks"*); the reorder is a pass over the text
  (`compiler/print/use_order.hero`), judged by its own guard before the printer, which still prints
  in source order.

### 4.16 Typed holes: `???`

`???` is a valid expression anywhere. It is **not an error**: the compiler tells you what belongs
there.

```
function centroid(ps: [Point]) -> Point
    sx: i64 @ 0
    for p in ps
        ???
    return Point(x: sx / ps.len(), y: ???)
```

```
hole at line 4
  position: statement
  in scope:
    ps: [Point]
    p:  Point
    sx: i64 (mutable)
  fields of Point: x: i64, y: i64
  nearby functions:
    dist2(a: Point, b: Point) -> i64
      "Squared distance. Avoids sqrt to preserve precision."

hole at line 6
  expected type: i64
  in scope: ps: [Point], sx: i64 (mutable)
```

A program containing holes does not produce a binary, but **it type-checks everything else.**

**Why this matters:** it lets a model work skeleton-first. Structure, then pieces, with the compiler
stating at each step exactly what is needed and what is available. Instead of writing 40 lines and
hoping, it writes 10 and receives guidance. The error rate drops because the model doesn't have to
*guess* types — you hand them over.

**Why it is cheap:** `???` is one extra AST node in the parser (ten lines), and when the type checker
reaches it, instead of computing a type it **prints what it already knows** — the expected type from
context and the symbol table, both of which the type checker holds anyway for its ordinary work.
There is no new mechanism; you are *exposing* information the compiler possesses and normally throws
away.

Two rules discovered by adversarial review (panel 000), both now normative:

- **A file containing `???` suppresses unused-binding errors.** Without this, §4.16's own example
  fails to compile: `p` is bound by `for p in ps` and used only *inside* the hole, which §4.4 would
  reject. The suppression is file-wide and lifts the moment the last hole is filled.
- **Hole suggestions are ranked by type-relevance, capped at 5, in deterministic order — and the
  cap is stated in the spec.** Unbounded "nearby functions" would flood a model's context on a
  5k-line compiler and vary with file layout, making identical holes give different guidance.
  **Corrected 2026-10-25** (panel 228's R6, ratified by the author on 2026-10-25): no revision
  of the specification has stated the cap, by the sitting's critic's searches of its history, and
  the suggestions are filtered by result type and listed in a fixed order, (module, name), not
  ranked. The cap is this section's own, five, and every list it cuts says by how many, in the text
  (`… and N more`) and in `check --json`'s `"more_in_scope"` and `"more_functions"`: a list cut in
  silence is one a reader takes for whole. The same report is a member of every `check --json`
  document since that sitting, below, the text staying on stdout.

Prior art: proof assistants (Idris, Agda) have holes, but for mathematicians. Nobody has them for
LLM code generation.

### 4.17 Errors written to be read by a model

A normal compile error is written for a human with the project open:

```
error: type mismatch at line 12
```

An LLM does not have the project open. It receives that line and must **re-read files** to
understand. Three conversational turns for a comma.

**Every error carries all the context needed to fix it:**

```
error: incompatible types
  at line 12:  save(user.id, user.name)

  save expects:  (id: i64, name: str)
  you passed:    (id: str, name: str)
                  ^^^^^^^^

  user.id has type str
  defined at line 4:
      record User
          id: str
          name: str

  possible fixes:
    - convert:  to_i64(user.id)
    - change save's signature to accept a str id
```

The signature, the record definition, where it lives, and two concrete routes. The model fixes it
**in one turn**, without opening anything.

**At the C boundary, in the specification's words** (panel 239's R6, ratified 2026-11-09). A refusal names what the specification names: a group, its header, its
`link` library, a module, a function, a record and its field, a size in bytes, and what a header
defines, and it says a module *reads* a header, as spec § 13 does; a file in a library is named by
its path, the one exact name of where a definition is; the header's own C words stand as the header
writes them (`long long`, `#pragma pack`, a macro's name), since spec § 13 sends the reader to the
header. It leans on no word of the machinery the specification does not use (*unit*, *archive*,
*link line*, *linker*, *object*, each `grep -ciw` 0 over it on 2026-11-09), nor on *member* in a
linker's sense, which the specification spends on a struct's member and a group's; it names every
record or library it is about in a fixed order, by name, never the order the compiler walked; and a
note cites the specification by its own section, *spec § 13*, never this document's, which a reader
holding the specification alone takes for its own section 4. (On 2026-11-09, 49 message lines in
25 files of `compiler/` still cited this document's sections, counted by `git grep -n -E '"[^"]*\(§[0-9]+\.[0-9]+\)[^"]*"' -- selfhost`;
defect 2377 owes their repair, and this clause leaves with it.)

**Fixes are tagged `certain | guess`, and only `certain` fixes are machine-applicable.** The
example above shows why: "convert: `to_i64(user.id)`" may be right, but "change save's signature to
accept a str id" is usually the *wrong* repair — and a model will apply whatever the compiler
blesses. A `certain` fix (insert the missing type annotation the checker just computed, rename to
the one in-scope candidate) may be applied mechanically; a `guess` is prose for the reader. The
golden convention enforces honesty: `x.hero` + `x.expected` (+ `x.fixed` where a certain fix
exists, and CI asserts that applying it makes the program compile).

**What `check --json` answers, and what a tool may write** (panel 193, ratified 2026-10-06; a
directory's answer panel 211's, provisional, author ratification pending; the specification holds
none of it). Every answer is a JSON document opening
`"schema": 2` and its `"kind"`: `"diagnostics"`, which `check --json` writes to stderr, a clean
program's holding `"diagnostics": []`; or `"applied"`, which `check --apply --json` writes to
stdout, beside `--in-place` too, holding as `"output"` the program `--apply` prints or writes, byte
for byte, the root as `"file"`, how many rounds wrote as `"rounds"`, and as `"not_applied"` the
certain fixes in another module, which a file named alone never writes, each `file:line` once. Every answer names
under `"read"` each file it read, every round's, once, with the SHA-256 of its bytes as first read,
so the root's before any round wrote, and `null` for a file holding a byte that is not UTF-8, which
is never lexed and takes no fix. Every answer holds `"notes"` after `"read"`, an array of the
sentences stderr says after `note: ` outside any diagnostic, each once, `[]` where none is owed:
today the one panel 235's R6 (ratified 2026-11-07) owes at every compilation that reads a `path`
entry, naming its folder as unverified; it was added with `"schema"` staying 2, so an answer
without it was written before it and says nothing either way. Every fix says where it applies, in the text as checked: its
`file`, always; `line` and `col`, `end_line` and `end_col`, lines from 1 split at `\n` alone and
columns from 1 in characters, the unit of the diagnostic's own, a `\r\n`'s line feed at its
carriage return's column; `byte_start` and `byte_end`, from 0 in that file's own bytes as stored,
the end excluded, an insertion's end its start; and `text`, the bytes it replaces. A fix whose span
is not one, or crosses from one file into another, carries no place. A `certain` fix says what
`check --apply`'s first round does with it, `"first_round"`: `written`; `withheld`, touching one
written and made again from the text that one leaves; `twin`, one written, again; `elsewhere`,
another module's, which `--apply` on a file never writes; or `malformed`. A `guess` carries none, and its
place is for showing. **A tool writes the certain fixes marked `written` and nothing else, at their
bytes, and asks again after any answer that wrote one, until an answer writes none**: that reaches
what `check --apply` writes when it is itself run until it changes nothing (one `check --apply`
stops at the stage that spoke first). The `text` and the digests guard the bytes a fix names and
the files read, not the program: a module edited since can make a written fix wrong, which the next
check tells. A flag no one answer can hold is refused at exit 2 rather than dropped, as each was
until defect 371: `--brief` or `--dump-scopes` with `--apply`, `--in-place` without it, and
`--brief` with `--json`.

**Every answer carries the program's holes, and says whether the list is whole** (panel 228's R1,
R2 and R7, ratified by the author on 2026-10-25; feature 2091, defect 2158). A `"diagnostics"`
and an `"applied"` document each hold `"holes"`, an array, and `"holes_complete"`, a boolean, true
exactly when every stage ran quiet, the list then every hole of the program in source order (§4.16's
report, one value rendered as the text and as these objects); beside a diagnostic, or after
`--apply`'s rounds rewrote the program, it is `false` and the list `[]`, since the type stage may
not have reached a hole. Every hole carries every key and none is ever `null`: `file`, `line`,
`col`; `position`, `value` or `statement`; `expected`, `asked` and `returns`, strings, `""` where
there is none; `in_scope` (`name`, `type`, `mutable`) and `more_in_scope`; `fields` (`name`,
`type`); `cases`; `functions` (`call`, `doc`) and `more_functions`; every type one the hole's file
can write, `""` where the checker holds none. **When `"schema"` moves**: when a member's meaning
changes or a member leaves. A member is added with what its absence means, and `"holes"` with
`"holes_complete"`, whose absence a reader takes as false, so an answer written before them reads as
not whole and never as finished, which a reader acting on `"holes"` only under a true flag gets from
json-c's and cJSON's idiomatic reads alike (measured by the sitting's critic). **A diagnostic's
code from `1.0.0`** (panel 232's R9, ratified 2026-10-29): a `1.x` renames no
code and withdraws none, and a mistake it told with one code it tells with the same code; a new code
may be added, and the words are never promised. Before `1.0.0` the codes the compiler can hand a
diagnostic are listed and held by the net (task 2266), so that a code vanishing fails.

**A directory operand writes a module where every root under it agrees** (panel 211, provisional,
author ratification pending; defect 607). `check <directory> --apply --in-place` takes every
`.hero` file under the directory declaring `function main` as a root, hidden directories and
`build/` passed over, and writes a file only where every root that reads it computes the same text
of it: a certain fix is certain for the program it was computed from, every `use` starting at the
directory of the file compiled (panel 099 R5), so one module can mean two things to two roots. A
root stopped before the stage that fixes a file, or not text at all, votes for the file as it
stands; a file the roots disagree on is not written, and it is named with the roots on each side.
The rounds repeat in memory, each reading what the rounds before agreed, until a round agrees on
nothing; then every write is asked before the first byte, and a symbolic link on the way, a file
with a second name, a file that cannot be written or one outside the directory refuses them all;
each file is written whole. **The directory is the set of programs that count**: a root above it
is not asked, and a file it reads can be written under it, so the author names the trees a
migration means, and a directory holding records or cases wrong on purpose is not one. A directory
with anything but `--apply --in-place` is refused as a file that cannot be read is, and with
`--json` as well at exit 2, one root's document being no directory's.

**Implementation cost: zero theory.** The type checker already knows all of this at the moment it
detects the error — which function, which signature, which record, which line. Today it throws that
away and prints one line. Instead, print it. An afternoon of formatting work.

This is also the most measurable thing in the project: count the number of exchanges needed to make
a broken program compile, before and after. Rust and Elm proved good errors transform the *human*
experience; nobody has designed them for the consumer that today reads more compiler errors than
anyone.

**One turn is promised per message, and the rest is counted** (panel 187, ratified 2026-10-03).
Every message is true of the program as written, and a `certain` fix repairs the mistake its
message names and writes nothing else; a message that breaks either is a defect that blocks. One
mistake is one edit its author owes: a habit carried down a run of lines is one, and each braced
block is its own. What a broken program costs beyond that is counted rather than promised: a
second message for one mistake, a mistake of the parse stage told only once another is fixed, and
a message off its mistake's lines, each read at a recovery round's gate on the round's compiler
against the trunk's over one frozen corpus of planted mistakes, a worse mutant being the finding,
and what that corpus cannot plant (two mistakes on one line, a mistake inside a failed arm's
body) pinned in goldens instead. A later stage's mistakes wait for the earlier stage's by design,
since `heroes check` runs a stage only when the one before said nothing. Part 11's metric 4
counts the exchanges themselves once it runs; where it measures a hidden mistake of the parse
stage costing one, telling that mistake in the same run joins the promise.

**`check` judges the program's text, and the verbs that compile its C judge the C boundary**
(panel 237's R4, ratified 2026-11-08). `check` starts no clang, so a refusal clang alone can
give, a binding's `ffi_*` and `shadowed_header` and `shadowed_macro` among them, is told by the
four verbs that compile the program's C, `build`, `run`, `test` and `--emit-c`, and `check`
exits 0 on a program they refuse at exit 1. Asking those refusals inside `check` would make a
two-line program's `check` about 4.2 times its cost (the sitting's compiler-engineer: 76.3
million instructions for `check`, about 244 million for the refusal's listing), the trade panel
082's R2 refused once on cost, *1.3–2.2× on every keystroke* (panel 237's R4 cites it as its
R3); the line is the C boundary, and feature 974 keeps its own question of a bindings module.

**Specific errors to include:**

- Reserved-word errors that dictate the fix. The likeliest mistake from a model writing on autopilot
  is `struct`/`enum`/`fn`/`let`/`var`/`function` used wrongly:
  ```
  error: `struct` is not a word in this language
    use `record`:  record Point
  ```
  Loud failure with the solution pre-written. Five lines of code each.
- `@name` in prefix position is a **syntax error, always** — so a model carrying a Python/Ruby prior
  fails loudly instead of producing something valid.
- A `}` alone in an `f` literal's text is `lone_brace`, `{{` and `}}` each writing one brace, its two
  guesses `}}` and the brace deleted (panel 184 R1, ratified 2026-10-01).
- `unused_binding` on a name a plain literal holds in braces quotes that literal and offers its `f`
  as a guess, so a forgotten `f` is told where it was forgotten (panel 184 R2, ratified 2026-10-01).
- A plain literal whose braces, read with an `f`, would be a hole naming something and only what is
  in scope is `hole_without_f`, its two guesses the `f` and the braces kept as text (panel 185 R7,
  decided by the author 2026-10-02).
- Type-inference failures on empty containers dictate the annotation (4.5).
- Non-exhaustive `match` lists the missing cases by name.
- Same-typed argument rule violations show the required labels.
- A statement after `return`, `break` or `continue` in its block is refused,
  `unreachable_statement`, naming the jump and its line (panel 184's R4, landed 2026-10-03):
  the line an indentation slip moved under a jump otherwise compiles and never runs, a loop
  that never advances in the sitting's own blind reading. `missing_return` reads
  `exit(code:)`, `assert false` and a `while true` with no `break` of its own as ends of a
  path, by their syntax, so a function whose path ends on one owes no `return` there.

### 4.18 Tests in the source

`test` is a keyword. `heroes test file.hero` compiles and runs all `test` blocks; ordinary compilation
ignores them entirely.

```
function dist2(a: Point, b: Point) -> i64
    dx = a.x - b.x
    dy = a.y - b.y
    return dx*dx + dy*dy

test "3-4-5 triangle"
    assert dist2(Point(x: 0, y: 0), Point(x: 3, y: 4)) == 25
```

**Why this is strong for the thesis:** there is currently no way to know whether an LLM *understood*
or merely produced something that compiles. With tests in the source you ask for function plus test
together and get an executable check in one shot. The cycle becomes: model writes, compiler checks
types, tests check meaning. And the tests sit *adjacent* to the function, so the model always sees
them together — maximum locality.

Cheap to implement: collect `test` blocks during parsing, generate a `main` that calls them in
sequence, print which pass. No new language concept. (Zig's design.)

**`assert` shows the source expression**, because the compiler has the source text:

```
assertion failed at line 12
  expression:  dist2(a, b) == 25
  left:        24
  right:       25
```

One extra string on the AST node, and it gives error messages that look like a mature language.

`assert` at the top of a function also reads as a precondition — leave that door open for showing
contracts in `???` output later, but don't implement it now.

**Doctests (runnable examples in markdown fences inside doc comments) are deferred to v2.** They are
a good feature — documentation that cannot lie, because it stops compiling — with precedent in Rust,
Python and Elixir. Deferred because they would be a *second way to write a test*, which the form
budget forbids until the first mechanism is proven.

**That condition expired and triggered nothing, so the paragraph is corrected underneath rather
than over (2026-09-13, panel 136, five seats, one veto on a route).** The `test` mechanism is
**proven**: 641 `test` blocks in `compiler/` and 545 in `examples/`, with the compiler's own tests
one of the three suites that gate every step. What survives the expiry is not a clock. **§1.7's
subtraction returns zero** — no `test` block, of 641, is deleted by a fence — and the *"form
budget"* this paragraph cites is **defined nowhere in this repository**, the sentence above being
its only occurrence; the rules it was reaching for are §1.7's subtraction test and §4.15's *exactly
one correct way*, which are named here instead.

**The repository's one instance of the form refutes the rule, and three seats found it without
conferring.** `compiler/parse/group.hero:41-44` is the only markdown fence inside a comment in the
whole tree; it documents `function extern_group` and holds an `extern` group. Run as statements it
is `error[expected_expression]` at column 5, exit 1, so the proposal stops the compiler compiling
itself on the day it lands; repair the parse and it fails again at name resolution, because the
module documenting it declares no `extern` group; and an `extern` group is a **Declaration** in the
specification's own grammar and never a **Statement**. The fence in this project is a **form
exhibit**, and at the FFI what is worth showing beside a signature is a declaration — which is what
§4.19's own illustration below and the specification's § 13 both are.

**And the three named ancestors are the wrong three.** Rust pays, by its own published
measurement, 775 seconds of compile time for one crate's doctests and eight attributes of dialect
`#[test]` does not need, having changed the default twice; Python's own documentation warns that
*"if even a single character doesn't match, the test fails"*; and **Elixir is not a third mechanism
at all** — `doctest MyModule` is a macro that generates ordinary ExUnit tests inside an ordinary
test module, opt-in per module. **The two this paragraph needed are Go and D**, unnamed in it, which
obtain the identical stated benefit with **no second test mechanism**: the example is a test, in the
file where tests live, and the doc tool pulls it into the prose. That is the direction Part 6
already chose in writing — *"`heroes doc` generates the document instead — one direction only"*. **A
doctest reverses that arrow; a documented test block extends it**, and the form that returns is
therefore the second one, which `heroes doc` reads (panel 253's R2): a `test` with a comment directly
above it, titled with a function's name and a colon, is printed as that function's example, so a
fence in a doc comment would be a second reader's text beside a tool that already reads the tests.

**Return conditions, falsifiable, any one of which reopens it**: `grep -rn '^test "' compiler/`
falls from **641 to ≤ 591** under a candidate implementation with the suites green and
`heroes fmt compiler/parse/group.hero` byte-identical · a grep for comment fences finds **four or
more whose first body line is not a declaration keyword**, today zero of one · **≥ 50 real fences**
exist and `heroes mutate` shows them raising the `compiler/` kill rate by **≥ 1 point** ·
`heroes doc` reads the Go/D form, and the question is whether a fence adds anything it does not.
**If it ever enters**: route R1 only (a second bounded pass over the doc spans producing a
synthetic `test_decl`, ~370-420 lines and zero exhaustive-match arms; the lexer route is vetoed,
because it contradicts `compiler/lex/scan.hero:83-85`'s written invariant that comments never influence
terminator insertion), the declaration-shaped fence decided in the specification's own text rather
than in the milestone, the clause the complete one at +61 tokens, and a name for a failing example
— today a failing `assert` carries no file and no line, `runtime/heroes_runtime.h:300-301`, so what
locates a failure is the author's title and a fence has none.

### 4.19 FFI

**Read 1.11 first — this is the section that carries the project's founding constraint, so treat its
ergonomics as a priority rather than an afterthought.**

The backend emits C (§3.1), so an `extern` declaration is Nim's `importc` design — the signature
plus the header it comes from, no external tool, no libclang, no generated binding files:

```
extern "sqlite3.h" link "sqlite3"
    constant SQLITE_OK: i64
    record Db tag sqlite3
    function sqlite3_open(path: cstr lent, @out: Db acquires sqlite3_close) -> i64
    function sqlite3_close(db: Db consumes) -> i64 when 0
```

**And it gained `acquires` and `consumes` on 2026-09-15** (panel 153, defect 043), for the same
reason the line below gives: this pair begins and ends a database's life, and a fence that shows it
unmarked teaches a binding that compiles, runs, leaks, and says nothing. Measured that day on the
same program, once against each fence: unmarked it prints its code and **exits 0 with an empty
stderr**; marked it prints its code and then `panic: 1 C handle(s) never given back … The first is
at 0x1030202c0`, **exit 134**.

**This fence said `out: ptr` and `db: ptr` until 2026-09-13** (M-handle-verdict, panel 145), and it
is corrected rather than annotated because a form this document SHOWS is the form a reader writes:
the two signatures above are exactly the two that defect 029 was filed against, where
`sqlite3_step(db)` passed a database where a statement belonged and nothing refused it. The
handle — a fieldless `record` in a group, with a `tag` and without `partial` — is now what those
pointers are, and `examples/sqlite/main.hero` is the running witness.

**And it is the specification's own fence, byte for byte, since 2026-11-08** (panel 237's R6,
defect 2322): `constant SQLITE_OK`, `lent` on the path, and `when 0` on the close, which SQLite
refuses while a statement is unfinalized, answering `SQLITE_BUSY` and leaving the connection open,
so a close bound without it counts a refused close as the connection given back, in silence. This
copy had stood without `lent` since the specification's fence gained it (2026-09-21, `e71d57ff9`),
and the sitting's spec-warden, building it, found it refused (`lend_kept`): a copy nothing holds
drifts. `tests/harness/suite_spec.hero`'s `design-copy` check holds the two identical since.

**The header and the link flag attach to a group** (panel 036): a head line, then indented
signatures — the shape `record` and `variant` already have, and the shape Rust's `#[link]` on an
`extern` block, cgo's preamble, Odin's `foreign` block and D's `pragma(lib)` all converge on. The
parser **flattens** it: one declaration per member, two spans on each, and no
later pass ever learns the word "group", because a declaration's index is function identity across
five modules. `ptr` is an opaque pointer whose only literal is `nullptr` — `null` belongs to the
foreign-word registry and stays there — and a C out-parameter is an `@` parameter, which §4.8
already compiles to a pointer. `inline` functions and `#define` constants are reachable
because the C compiler sees the real header. **A function-like macro is not, and this sentence
said it was until 2026-10-02** (panel 185 R1, defect 143): the probe calls its callee in
parentheses, which is what holds a fortified `memset` to its widths (panel 092) and what no macro
expands under, and a macro has no parameter types for clang to hold a declaration to, so a call
through one checks none of them (`WEXITSTATUS` declared `status: u8` read four bytes of one,
AddressSanitizer exit 134, measured by that sitting). A refused build asks the header which of its
names are macros, and such a name is `error[ffi_macro_name]`, whose note drafts the repair: a
`static inline` function in a header of the program's own that calls the macro, bound by `extern`
like any function, every C type in the draft a placeholder the author fills from the macro's
documentation, never the declaration's.

A name its header marks deprecated binds and builds silent: a deprecation is advice about a
program, not a mistake in it, and this language has no warning level (panel 208).

**And a header's own code fails closed** (panel 245's R1, ratified 2026-11-12,
https://github.com/heroes-lang/heroes/issues/2475; defects 2464 and 2469). In the region a group's
header is compiled in (`emit/header_region.hero`), every warning clang gives is an error, `-Werror`
on each unit's line, but those the region passes over as a library's style, `-Wall`'s and sign
conversions, and a deprecation, quiet there as after the region, so a door calling a deprecated
`sprintf` builds silent; and those it tells and never refuses, a `#warning` (defect 248) and a
`#pragma message`. `-Wimplicit-int` and `-Wuser-defined-warnings`, which the region's `-Wall` ignore
took, are errors again after it, and so, since defect 3183 (2026-12-08), are four slips of `-Wall`
that are no library's style: `if (r = n)` with the rest of `-Wparentheses`, a line indented as if a
branch held it, `n = n;` and `n == 3;`, raised by the runtime's own pair around the groups' includes
(`emit/region_slips.hero`), and since defect 3202 two more that read memory wrong, a `char` used as
an index and `sizeof` of an array parameter, while a library's unused `static` function stays
quiet. Until then the region was a list of what stays an error, and every
other warning clang gave in a door's body printed at exit 0: an `int` shifted by 40 printed `2`, a
call its header's `diagnose_if` warns of built silent (both at batch 31's base, 9febdd6c3), and the
sitting measured a `strncat` sized wrong dying of SIGTRAP, a `free` of no heap object of SIGABRT,
and libcurl's own checker of a value handed past `curl_easy_setopt`'s `...` raw, 14 of its critic's
17 shapes refused at `-O0` since and none at exit 2; a list of words would have left raw a word clang
adds later. **No note tells an order the unit refuses**: the trials that tell one compile under the
unit's words, and where the order as written compiles under clang's syntax pass, the unit was
refused for what only code generation says, so every trial generates code (`-c -femit-all-decls`),
and where that compiles too no order is told (`cli/order_search.hero`): until then a header's
`static implicit_x = 3;` was told to go below `stdio.h`, and then above it (defect 2469), and curl's
checker *compiles after `stdio.h`*. **One verdict at every level**: a unit compiled above `-O0` that
includes a group's header is compiled once more at `-O0` with its own words, its object discarded,
and a refusal there is the unit's and says that compile made it (`cli/region_level.hero`), since a
call to a function a header marks `warning` is told at `-O0` and, inlined away, not at `-O2`. It
costs one more compile of such a unit on a cold build above `-O0`, +24 % to +95 % of that unit's own
compile in instructions retired over the sitting's three units, nothing warm and nothing at `-O0`,
and the unit's key names that compile's words. The cost kept, said: a default warning outside
`-Wall` about a construct C defines is refused with the rest (`-Winitializer-overrides`), which met
none of the 496 tracked programs binding a header; the conservative alternative, an enumerated list
leaving six words raw, is the sitting's record for the author.

***The contextual words are one family, and this is its rule*** (panel 234's R8, ratified
2026-11-06; panels 094, 109 and 114 had each stated a part of it). A word the compiler reads in one position and nowhere else is a contextual word, never
a keyword (panel 109, of `owned`), and a name everywhere else, so a program may still call anything
`owned` or `tag`: panel 234's critic bound POSIX `link` as `extern function link(...)` and ran it,
and ran fields and parameters named `tag`, `owned`, `when`, `rest`, `zero` and `lent`. The family is
closed and enumerated (panel 114): `contextual()` in `compiler/keywords.hero` lists its sixteen
words, `heroes grammar` prints that list, the `grammar` suite holds the parser to it, and the
specification writes every one. A new mark joins it on those terms, one position, a name everywhere
else, written in the specification, and still owes its ticket under Principle 0; a second notation
for one idea is refused (panel 094), and so is a general annotation syntax: the spelling is a word,
not `$if` (panel 114). **What blocks a C name is the other two lists**: the 21 keywords of
`keyword()` in `compiler/keywords.hero` and the 23 foreign words of `declared_word` in
`compiler/foreign_words.hero`, in 17 arms (counted 2026-11-06). For those the packages take the
routes the compiler already prescribes, built and run at that sitting on this Mac and Linux arm64: a
function through a `static inline` rename in a header of the package's own (`c_raise` for
`<signal.h>`'s `raise`), a field of a group's record through `#define kw_<word> <word>` in such a
header (`kw_constant`). No new form is owed for either: the ffi-pragmatist's scan of the milestone's
own headers, on this Mac and Linux arm64, found no function and one field so spelled, `function` in
OpenSSL's provider dispatch struct, which no package binds; the spec-warden's dump found `constant`
in glibc's `struct timex`, which no package binds either; and the one function the scans found
beyond those headers, `raise` in `<signal.h>`, takes the first route, built as `c_raise` (the
critic's G13).

**A module's headers are included in the order its groups are written, and the order is
load-bearing** (panel 204, ratified 2026-10-10; the sentence panel 091 found owed, carried by
https://github.com/heroes-lang/heroes/issues/970).
A module's unit opens with the compiler's own headers, its prefix: `heroes_unit.h`, which reads
`heroes_runtime.h`, whose integer types are spelled from clang's builtins and which brings only
clang's own `stdbool.h` and `stddef.h`, then `hero_os.h` (`SEEDS` in `emit/externs.hero`); no
header of the C library is read before the groups (panel 205 R3, defect 568). Then, between
`heroes_guard_open.h` and `heroes_guard_close.h`, each header the module's groups name, once, where
its first group stands, a group holding only records in its place like any other; after them, the
headers of each record of another module's group the unit spells, read as that module reads them
(§4.1; the paragraph below). After the guard's close
comes `heroes_standard.h`, which reads `<stdint.h>` and `<math.h>` and defines again from clang's
predefined macros the ten of their names the unit's own C writes (`INT64_C`, `UINT64_C`,
`INT64_MIN`, `HUGE_VAL`, and since defect 567 `INT8_MIN`, `INT16_MIN`, `INT32_MIN` and `INT8_C`,
`INT16_C`, `INT32_C` at a division's own width), which the guard gives back undefined. Every probe of the unit reads the
same list, its plan's (`emit/unit_plan.hero`). A
header that needs another's names compiles only below it: `<jpeglib.h>` declares
`jpeg_stdio_dest(j_compress_ptr, FILE *)` and includes no `<stdio.h>`, so its group is refused
above a `stdio.h` group and builds below one, and the prefix is why it fails at `FILE` rather than
at `size_t`. A header's `static` declaration takes the calls of every later declaration of its name in
the unit (C11 6.2.2), a later group's binding and the C this compiler writes for another module's function
alike, which clang never refuses: such a name is refused at the group whose header first makes it `static`,
`ffi_header_refused`, and no order is told that would put the `static` first (`cli/bound_static.hero`;
defect 3177, 2026-12-08: a door's `static inline double sqrt` above a `math.h` group binding `sqrt`
printed `666.0`). A bound name whose `static` definition stands in a file its own group's header reads
alone is that group's own door wherever the unit first reads it, the file asked of clang and never of the
order (`cli/static_defined.hero`, 2026-12-08: `lib.h`'s one `extra`, read first through a header that
defines its switch and includes it, was refused at that header). A header's `#ifndef` default takes an earlier header's definition, so two headers can
mean another program in the other order (`cfgone`: `3 50` against `3 10`). Where two headers define
one macro two ways, which C11 6.10.3p2 forbids and clang only warns of, the unit is refused
(`-Werror=macro-redefined`, panel 204's R2, `cli/macro_twice.hero`), told what the order it reads
them in and the other order make of the macro, and drafted, as a `guess`, a header of the program's
own that includes the two with an `#undef` between them; where each defines it only if no header
before it has, as the compiler-engineer's `dual` does, both orders build and mean two programs, and
this paragraph is what says so. A header clang refuses where its group stands is told what the
program needs instead of a repair, each asked of clang on the failure path alone
(`cli/header_order.hero`, panel 204's R3): the move of another group of its module after which the
unit compiles, saying so where the move makes a bound name read otherwise; else the header of C's
own it needs before it; else, for a header not beside the program, the header of the program's own
the line it needs goes in. **No pass sorts, thins or moves this list** but the repeated header, dropped at its second group, and a change to it
changes what programs mean, so it is a sitting's (CLAUDE.md § 4). **Until panel 204 a record-only
group's header came after every other** (panel 061's second walk): `extern "stdio.h"` holding only
`record CFile tag FILE` above `jpeglib.h` was refused *unknown type name 'FILE'*, and the same
group with a function in it built. The prefix comes first in every unit, so no group's header is
read before it, and a line of C between two headers, a `#define` or an `#undef`, has one place to
go: a header of the program's own that includes the two with the line between them, which one
group then names in their place. **A switch reaches a module's headers only from its first group**
(panel 205, ratified 2026-10-10; the spec-warden's sentence). A macro libc reads once, at its first
header (`_GNU_SOURCE` at glibc's `features.h`, `_POSIX_C_SOURCE` at Darwin's `sys/cdefs.h`), is
defined in a header of the program's own that the module's first group names, and no header of the
compiler's own that reads one comes before it. Until panel 205 the prefix's `<stdint.h>` and
`<math.h>` came first and latched every such switch: `sched_getcpu` was refused `ffi_unknown_name`
on Linux arm64 through a header defining `_GNU_SOURCE`, the message saying it declares no such
name, and `strlcpy` stayed declared on this Mac under `_POSIX_C_SOURCE 200112L`. A macro a header
tests itself (`_XOPEN_SOURCE` for `<ucontext.h>`) worked from any earlier group, and does. **This
paragraph said until 2026-10-10** that a switch written there *is still read after the prefix, so
it reaches no header the prefix has read (defect 568)*, true of the compiler it described, which
left a program no place for one. A name a header declares only under such a switch is told so
rather than *declares no*: a refused round asks the header again under `_XOPEN_SOURCE 700` and
under `_GNU_SOURCE 1`, and a name found there is *`sched.h` declares
`sched_getcpu` only under `_GNU_SOURCE`: define it in a header of your own that this module's first
group names* (`cli/switch_ask.hero`). And a `pkgconfig` answer's words, its `-D` among them,
reach only the units that read a header a group naming that library names (defect 572,
`emit/pkgconfig_headers.hero`), never every unit of the program: until then a module binding `wcwidth` from `wchar.h` built only
where `main` named `ncursesw`, and was told *declares no* otherwise.

**A function a group binds is called from its own library, in every module and every order of the
modules, or the program is refused** (panel 239's R1 to R3, ratified 2026-11-09; decision 2374; defects 2363 and 2378). A linked program holds one definition of a C name,
and which of two a call reaches is the libraries' order, or on Apple's linker the names' order
too; clang holds a bound function to its header and to nothing else, so `pick` bound from `a.h`
with `link "a"` reached another library's `int pick(int *)` at exit 0 and died by a memory fault.
So the link itself is asked who supplied each name a group binds and each name the runtime calls
(GNU ld's and lld's `--trace-symbol`, Apple's linker's map, kept off the author's screen and never
published), and where the program names two or more libraries, two links beside it: the libraries
in the other order, every other word where it stood, and every library file of objects loaded
whole, which names a definition no order loads (`ab`: Apple's linker takes the group's own `pick`
in both orders while another library's own call reaches it). Refused `ffi_defined_elsewhere`, on
the binding or on the group whose library is at fault, both files named, in every order of the
modules and under every name: a name a group binds that a library the program names for another
group supplies; a name of a group naming no library, the C library's, that a library of the
program defines over the platform's (`puts`); and a name the runtime calls or defines that a
library of the program supplies (`printf`, `hero_print_end`, which the link refused as a duplicate
and the compiler told as its own `internal error` until then), **unless a group of that library
binds the name**: an allocator that replaces `malloc` on purpose says so by binding every name it
replaces, with no new form. **A name a member of the platform layer calls is the runtime's**
(amended 2026-11-13, batch 34, defect 2489): the layer's members (`runtime/platform/`) stand in one
archive on every link line and the linker takes those a program calls, so the names a member calls
were none of the names the link was asked about, and a library of the program defining `socket`
replaced the layer's own call at exit 0. Each member's needs are now asked while its object is
linked alone and recorded beside the archive, which is served only with its record
(`cli/supplied_kept.hero`'s `alone_needs`, `cli/layer.hero`); the members the link took are those
that supplied a traced name, and their needs are judged as the runtime's are, in each order and
loaded whole, told on the library's group with the member that calls them
(`cli/supplied_judged.hero`). A member the link did not take is never judged, so the clock alone
links beside that library, and *a name the runtime calls* reads, here and below, *a name the
runtime or a member the link took calls*. **What is never judged** is a library the program does not name, so
`link "m"` taken from Apple's `libsystem_m.tbd` and `link "pthread"` from glibc's `libc.so.6` pass
with no list of the platform's libraries. **What is not refused**, said: a name no group binds and
the runtime does not call, defined by two libraries the program names and needed by a third, since
static FFmpeg and static X11 carry identical copies on purpose and no symbol tells one from two
different definitions, a known cost kept by the author's ruling of 2026-11-09 on decision 2374's
second question (defect 2375) and pinned by the net's own case that builds it (`intern`, `100 2 7`);
and a shared library's second definition of such a name. **On Windows** (defect 2376, measured on
the Windows box with clang 23.1.1 driving lld-link and MSVC's link.exe, 2026-11-09, where both took
the first library's definition in either order and a DLL's `puts` died by a memory fault) the link
is asked by its map, `/MAP`, which names the library and the object or DLL of each name, the probes
load every library file of objects whole with `/WHOLEARCHIVE:`, and their answers are kept by the
files the link line's own `-L` folders hold, the map naming a library by its name alone
(`cli/supplied_windows.hero`); a library's duplicate of a name a library the program does not name
defines, as `fflush` against Windows' `libucrt.lib`, is told on its group. **What it costs**: the
probes' answers are kept by the link's words, the compiler that links them and the key of every
library file the links read (`cli/supplied_kept.hero`), so a warm build runs its own link alone,
and a library rebuilt, removed or shadowed is asked again; measured on this Mac on 2026-11-09,
every link counted, a warm build naming one library +5.4%, two files of objects +6.7%, two shared
libraries +6.5%, none +0%, where the sitting's route without the kept answers cost +6.3%, +51% and
+30% (`cli/supplied.hero`). **The specification gains no sentence** (the sitting's spec-warden):
spec § 13's *`link` a library when the symbols need one* already gives the meaning, and what is
refused is what no order and no name can make mean it, as with the other refusals this section
names.

**A library and the header that declares its names come from folders the build names, or
neither** (panel 245's R3, ratified 2026-11-12,
https://github.com/heroes-lang/heroes/issues/2475; defect 2448). A header the build finds through
`CPATH` or `--include` describes the release of its folder, and the link takes `-lcurl` from
wherever the line's folders and the platform's hold one: `extern "curl/curl.h" link "curl"` built
under `CPATH=/opt/homebrew/opt/curl/include` printed `header 530176` beside `library libcurl/8.7.1`
at exit 0 (batch 31's base, 9febdd6c3), and the sitting measured readline 8.3's library under
`--library` beside the SDK's libedit header, its own record read back `0` for `42` and a heap
overflow under `--sanitize`. So for every name a library the program names supplies, the names a
door's body reaches included (`cli/header_bodies.hero`), the header clang read for its declaration
and the library file the link took come both from folders the build names or both from neither
(`cli/supplied_paired.hero`, from the link's own answer above): for a header the folders panel 237
counts (the program's own, `--include`, a package's `-I`, `CPATH`, `C_INCLUDE_PATH` and
`CCC_OVERRIDE_OPTIONS`), for a library `--library`, a package's `-L` and `LIBRARY_PATH`, read from
clang's own link job, an empty element naming the working folder. Otherwise the build is refused,
`ffi_unpaired_release`, exit 1, one refusal per library on its first binding, both files named and
a remedy measured to build (`cli/supplied_paired_words.hero`), never `pkgconfig` to a group that
asks it already. A name only the program's own folder declares is the program's word and is not
judged. **A `pkgconfig` group's pair is judged on the package's whole answer** (amended at the
landing, 2026-11-11, defect 2480, recorded on decision 2475): `pkg-config` leaves out a folder it
counts as the system's, so where the rule would refuse, the package is asked again with its system
folders kept, and a pair whose library its answer names with `-l`, whose header's folder it names
and a folder of whose library file it names, by path or by the file's bytes, is one release
(`cli/supplied_halves.hero`); a `link` group is never asked. **The tie**: a folder clang's link job adds on its own is the platform's whichever way the
line or `LIBRARY_PATH` also names it, but only where no other folder clang adds holds a file of that
name with other bytes (`supplied_names.tied`), measured by the sitting on Linux arm64, where without
it a paired zlib build was refused four ways, and as first worded a planted second release built and
ran. **And `machine_locked_path`'s note names both halves** (its P4): an absolute header path is
told to set `CPATH` and pass `--library` with the folder holding its library, the two halves of one
release, or to let `pkg-config` answer both. **What it does not see, said**: two halves each named
by unrelated words build at exit 0, and the loader may pair another release at run time
(`DYLD_LIBRARY_PATH`); the rule judges what the build names and stops at the link. The
conservative alternative, P4 with the rule in the fault's direction only, is the sitting's record.

**A record a group binds is laid out, in every unit that spells it, as its own module's unit lays it
out** (panel 239's R4 and R5, ratified 2026-11-09; defect 2364). Where another
module's unit reads the record's header after headers its own module's unit does not read before
it, clang's record-layout dump of each unit's header list is compared, the size, the alignment and
each field's byte and type (`cli/agreed_layout.hero`): a macro another header defines, a `#pragma
pack` another header leaves set, a hidden field a macro adds to a `partial` record and a union a
macro widens each move it, and a field's type assertion sees none of the last three. Where the two
readings differ, the compiler orders the other modules' headers in that unit, one block per module
owning such a record, the blocks sorted by those modules' names and tried in every order of up to
four, then each preceded by its owner's own earlier headers (`cli/agreed_order.hero`); the unit's
own headers stay first, as the paragraph above requires, and the first list under which every
record agrees is the unit's. `--emit-c`'s one file is one more list, its blocks every module's own
headers. Where no list agrees the build is refused before any unit compiles,
`ffi_record_two_layouts` (`ffi_one_file` for the one file), told where the reading module spells the
record, the two sizes, the first fields that differ and what each module reads before the record's
header named (`cli/agreed_told.hero`), never as `ffi_field_type` against a header read alone, where
the field is right. Where the reading unit's own list does not compile, nothing is compared and the
unit's compile says why, so panel 204's ruled `ffi_header_refused` of a record whose header compiles
only after its module's earlier one stands. A build whose units spell no other module's group record
asks clang nothing more, the compiler's own among them; such a build is not therefore one program with its
one file, since an object of static storage a header defines is one object in each unit that reads it and one
in the one file (panel 268, defect 3175: the sitting's programs print `0` from the units and `42` from the
one file).
A header of the program's own stands in that file before the platform layer's
members, which a build compiles alone: where one changes a member, clang
refusing it or reading a line of it otherwise, the file is not written,
`ffi_one_file` on the group that names the header (`cli/layer_beside.hero`).
Until this sitting two other modules'
records read in one unit followed the order the modules were walked in: a correct program was
refused with a false message whose fix led nowhere, four shapes built at exit 0 and printed a wrong
value, and panel 238's walk by module name made each follow the names instead. **The specification
gains no sentence** (the sitting's spec-warden): spec § 13's *A group's `record` is the header's
struct* already gives the meaning, and what is refused is what no order of the headers can make
mean it, as with the other refusals this section names.

**A `constant` is the group's second kind of member, and its value is the header's**
(panel 038). It carries no body — inside a group a declaration is a *signature, not a
definition*, so `function` gives up its code and `constant` gives up its value:

```
extern "curl_bound.h" link "curl"
    constant CURLOPT_URL: i64
    record Curl tag CURL
    function net_set_url(handle: Curl, url: cstr lent) -> i64
```

The group names the program's own `curl_bound.h`, which includes `curl/curl.h` and defines the door
`net_set_url` (`examples/curl`). Until 2026-11-10 the fence bound `curl_easy_setopt(handle: Curl,
option: i64, value: cstr) -> i64` directly, a binding panel 243's R1 refuses on `value`, which falls
past the prototype's `...`.

**`handle: ptr` until 2026-09-13**, corrected with the fence above and worth its own sentence,
because this is the binding that decided the form's SPELLING. `curl/curl.h` reads
`typedef void CURL;` on this Mac's SDK — a struct only under `CURL_STRICTER` — so there is no
`struct CURL` to name, and panel 145's completeness critic used exactly this header to correct the
`struct <tag> *` spelling every seat had proposed to the header's own name, starred. The tag is
**the author's word and the identity**: `Curl` is `CURL *`, and the emitted C says so thirteen times.
**This sentence said the tag is written *verbatim* until 2026-09-15** (panel 152 R4, defect 037),
and that was true of the emitter and false of the language: `netdb.h` declares `struct addrinfo` and
gives it no typedef, so `record AI tag addrinfo` emitted `addrinfo *` and clang refused it, and the
binding that C names with two words had no spelling at all. The emitter still writes the author's
word. Where clang refuses that word with *must use 'struct' tag to refer to type 'addrinfo'* — a
message it produces only when the bare word names a struct tag of exactly that spelling — the
compiler supplies `struct` in front of it and compiles once more, and never a name the author did
not write: a misspelled tag gets *unknown type name* from clang and stays `error[ffi_unknown_name]`.
Two routes were refused on measurement before this one was taken. A spelling read from the header's
own AST cannot disagree with the header, and `record Db tag sqlite3_stmt` gives two
`error[ffi_parameter_type]` today and zero under it (panel 151). A one-bit probe — does `struct X`
compile? — answers yes for a misspelled X too, because `struct nosuchtype *p;` is legal C (panel
152). **The falsifier, under CLAUDE.md § 12: the narrowing is wrong if any binding refused before
2026-09-15 builds under it.** `tests/golden/fixedbugs/fixedbugs-a-misspelled-handle-tag-stays-refused.hero`
is the case that would go green.

Until M-header-constants the sentence above said `#define` constants were *reachable*, which
was true of the C compiler and false of the author: nothing in the surface could name
one, so `examples/curl/main.hero` wrote `10002` with the `CURLOPTTYPE_STRINGPOINT + 2`
derivation in a comment and nothing checking either. `heroes mutate`'s twelfth operator
scored that at **five sites in `examples/`, none caught by anything** — the same shape as
panel 036 rider 3, one milestone later, in this section.

The mechanism is the assertion §4.19 already emits, asked of a token instead of a call,
plus one more that only a value needs:

- `_Static_assert(HERO_RET_INT(CURLOPT_URL), …)` — the **same** `_Generic` macro set,
  unchanged; 17 of 18 real header constants pass it as written. Declaring `M_PI` as `i64`
  would otherwise convert `double` to `int64_t` on the way out of the accessor and make
  the constant **3**, silently, with every flag in CLAUDE.md §7 satisfied.
- `_Static_assert(__builtin_constant_p(CURLOPT_URL), …)` — the header must hold a
  **value**, not an object. `stdout` is `#define stdout __stdoutp` over an `extern FILE *`
  and `errno` is `(*__error())`; a zero-argument accessor over either returns whatever it
  holds *at the time of the call*, which is the mutable global §4.2 forbids arriving
  through the back door. Nim, Swift and Go all accept naming a C object; Zig refuses it by
  accident, as a comptime failure its own tracker calls a bug. Refusing it as a *rule*
  appears to be new (panel 038's historian, sourced). The builtin is itself a constant
  expression even when its argument is not, which is what keeps the failure inside an
  assertion carrying *our* message.
- **The accessor is mangled**, and this is the one exception to CLAUDE.md §7's rule that
  `extern` names pass through unmangled. Unmangled, `int64_t SQLITE_OK(void) { return
  SQLITE_OK; }` has the macro eat its own definition. A linker name must survive; a
  preprocessor name must not appear.

Two of the seven boundary types are refused in the checker, and both reasons are facts
about Heroes rather than about any header: a `str` carries the runtime's own magic word
(declare it `cstr` and convert with `to_str`, §4.20), and `()` is a type rather than a
value. `bool` is **not** refused there — clang in C11 mode, `-std=c11` or `-std=gnu11` alike,
spells `true` as `1`, so its type is `i64`; but that is a premise about the world and the
per-constant assertion asks the token instead (CLAUDE.md §11). The sentence used to name
the flag, and panel 047 changed the flag: the fact survived, measured on both dialects and
both platforms, while the reason given for it would have expired in silence.

What this does not buy: a wrong *number* is now impossible rather than unnoticed, and a
wrong **name** is still the dominant remaining FFI mistake once a binding names a hundred
constants — which is why a name no header declares became its own diagnostic
(`ffi_unknown_name`) in the same milestone, carrying clang's own typo correction as a
`guess`.

**The emitter emits `<header.h>` and never `"header.h"`, and passes `-I<directory of the .hero
source>` after the runtime's.** Measured, and it is not a preference: with a decoy `sqlite3.h`
beside the generated unit in `build/<hash>/`, the quoted form read the decoy **with zero
diagnostics under `-Weverything`** — panel 020's decoy-`runtime/` finding relocated to a header,
where the `_Static_assert(HERO_RUNTIME_ABI)` that rescued it there cannot be written. The quoted
form also fails the case it was chosen for, an author's own `mylib.h`, because the translation unit
lives in `build/` and `""` searches the *including file's* directory.

**Every `extern` carries a `_Static_assert` over a `_Generic` on its return type**, and without it
§4.19's central promise is false. The emitter does **not** re-declare the signature — re-declaring
gives `conflicting types` five times out of five on SQLite, since Heroes' `i64` is `int64_t` and
every entry point returns C `i64` — so it emits the `#include` and the calls, which is what Nim's
`importc` does. In that mode clang checks the *call* and nothing else, and four wrong bindings out
of six compile clean: `extern function sqrt(x: f64) -> i64` exits 0 and prints `1`. The assertion's
controlling expression is a call that C11 6.5.1.1p3 does **not evaluate** but does type-check, so it
costs one line per `extern` in the generated C and nothing at runtime; eleven of eleven correct
ladder bindings pass, and `size_t` — which has no signed C spelling — turns from silent into a
compile error. **Clang verifies the declared signature against the real header** is therefore a
true sentence, and this is the mechanism that makes it one.

**Half of that paragraph was booking a hole as an achievement, and panel 041
measured the other half.** A `size_t` return is a compile error and there is **no
declaration that is not one**: `extern function strlen(s: cstr) -> i64` raises
`ffi_return_type` whose note says *"correct the result type"*, and no result type
exists to correct it to — so the most basic function in C cannot be bound in this
language by any spelling. What makes the paragraph above true is that the wrong
binding is caught; what it does not say is that the right one is unwritable. The
gap is **type-checking only** and not the ABI: `int64_t`↔`size_t` round-trips
losslessly at all four edges on arm64 and x86-64, compiled both directions
(panel 041, `e4-abi.c`). The four-rung ladder never met this because it binds only
`i64`, `cstr` and `ptr` returns — it passed by choosing the functions whose
signatures have no unsigned in them, which is a fact about the corpus and not
about the mechanism.

**A group's `record` is the header's struct, and a C union inside it is the header's too**
(panel 186, ratified 2026-10-02 on the author's *1a 2a 3a*). The layout is clang's: a screen of
positional initialisers lets C vouch for a record that names exactly the struct's members, and every
other record is read from clang's record-layout dump, which proposes names only, every verdict
being C arithmetic on the header's own offsets and sizes (`cli/layout.hero`,
`emit/layout_check.hero`). The union rule is one predicate, a declared field that lies in a union
shares its bytes, and two operations answer to it. **Comparing** a record, hashing it or keying a
map by it is refused unless each such field is an integer, a pointer or an array of them as wide as
the union (R3). **Building** follows the construction-arity rule (R7, home (a)): a record names one
or more members of each union and reads any, and is built naming exactly one, an anonymous struct's
fields counting as one, and every field outside the unions. So a construction may name fewer fields
than its record declares, and which fields it leaves out is **judged by `build`, from clang's
layout**, at each construction's own line (`emit/layout_sites.hero`): a field left out shares a byte
with one the construction names, and no two it names share one. `check` holds only the labels,
named, each a field, once each and in the declared order (`check/group_fields.hero`), because the
header is read at `build` and never before. **The cost, put to the author in those words before the
yes**: for an `extern` record, a forgotten field in a construction is told by `build`, not by
`check`; still a compile error at its line, never a wrong value. What it bought, measured on this
Mac the day it landed, each at exit 0 with no warning and no C beside the program: `SA` built
holding `f` while `i` is read, and an SDL3 event built as `SDL_Event(type: 0)`, polled, and read
through `user.code`.

**A group's record lent read-only crosses as C's pointer to `const`, since 2026-10-18** (panel
217's R3, ratified 2026-10-17, landed at M-readonly-lend): a C parameter declared `p: Pt lent`
with no `@` is the header's `const struct pt *`, the caller's place, which C reads and never
writes. The ffi-pragmatist's four conditions are the form's own: (a) it crosses typed, through a
probe whose parameter carries the `const` (`emit/probe_params.hero`), never `void *`; (b) the
read-only question defect 411 asks of a `cstr` (`emit/ffi_read_only.hero`) is asked of the
record, so a header that takes a pointer to a writable struct refuses the binding in the
compiler's own words; (c) a read-only lend past a header's variadic prototype is refused
(`ffi_writable_parameter`, `emit/ffi_past_prototype.hero`), C being free to write what `...`
receives, the record here and the `cstr` at defects 2102 and 2103; (d) an `@` argument of the
same call reaching the place is refused as at a Heroes call, where C's `restrict` would let two
optimisation levels answer differently. Its padding is written zero before the call, as an `@`
lend's is (panel 215's R1). **What stays open, recorded by the sitting**: C writing through an
address a binding let it keep, which the specification states in § 13 and no check reaches; and
a pointer C hands back into a read-only lend with its `const` cast away, which issue 1292 (panel
171) records as left open for strings.

**The remaining accepted loss:** no automatic binding *generation* — declarations are still written
by hand, they are merely verified. A C++ library is still reachable only through a C API it ships (below; this said *only through a shim*
until 2026-12-07, panel 268).

**A shim is a header of the program's own** (panel 268, the author's answer *7d* of 2026-12-07 to decision
3169): its `static inline` functions, its *doors*, take and answer scalars, pointers and the header's own
structs, by value or by pointer, for what no group binds: an argument past a `...`, a function-like or
`_Generic` macro, a name Heroes reserves. A record by value in or out, a union, a nested, packed or bit-field
record and a callback receiving a record bind through an ordinary group and need none (24 shapes, bound by that
sitting's ffi-pragmatist). The header's text is compiled into every unit whose C reads it: the unit of each
module whose `extern` group names it or names a header that includes it, and each unit whose C names one of its
groups' records, a module that only passes such a record along among them; each under its unit's words and the
region a header's code is held to (a fetched package's unit with the package's own search path), so
`--sanitize` and `leaks --atExit` judge a door as the program's own C, at `-O0`. Nothing is compiled apart from
a unit, whatever the file's suffix: no `heroes cc`, no `compile` clause. A C++ library is reachable through a C
API it ships, bound like any C library (snappy's `snappy-c.h`, run at that sitting); one with none stays out of
reach until a program the chain owes needs it, and a `compile` clause on a group's head line naming a C++ file
(panel 036's P2) is the candidate then.

**A door holds no state of its own.** Every object of static or thread storage a header defines, at file scope
or inside a function, `const` or not, is one object in each unit that reads the header, and so is every function
it runs at load: a value one module's door writes is not the value another module's door reads (`0` printed for
`42` at exit 0, the sitting's programs), and the compiler does not yet refuse it (defects 3175 and 3179). State a
door needs lives in the program and is handed to it by pointer, or in a header one module's group alone names,
the other modules calling its doors through that module's functions, or in one object a header declares `extern`
and a second header defines, which one unit alone reads (the route `ffi_missing_link`'s note drafts). **And a
door's names are its own**: it defines no name the unit declares or binds elsewhere, no other module's function
and no function a later group binds, and no external name the C library or the runtime defines, since a `static`
definition takes the calls of a later declaration of its name (defect 3177) and an external one replaces the
library's for the whole program (defect 3178).

**Corrected 2026-12-08, defect 3175**: *the compiler does not yet refuse it* is false of the objects since that
day. Once the units compile and before anything links, `--emit-c`'s round included, a unit whose header list
defines an object of static or thread storage is compiled once more at `-O0` with its debug information, and a
declaration, its file and line, that the code of two units holds as a modifiable object of internal linkage is
refused `ffi_defined_twice`, the object, its storage and the modules named, the note giving the three routes above
(`cli/held_twice.hero`, `cli/held_ir.hero`). Keyed by the declaration, so two headers each defining a `static` of
one name build; asked of the code, so an object no unit's code keeps builds; and a `static const` object, which
each unit holds as a constant of one value, builds too, its address the one thing two units see differently
(`k-ident`, the residue panel 268's compiler-engineer wrote down). The function a header runs at load is still
defect 3179's.

**Corrected 2026-12-08, defect 3179**: the sentence above is false of the function since that day. A function the
`-O0` code of two units runs at load or at exit, a header's `constructor` or `destructor`, is refused
`ffi_defined_twice` by its declaration, the times it runs named: each one `@llvm.global_ctors` or
`@llvm.global_dtors` names, and each one a function of clang's own registers with `atexit` at load, as clang does a
`destructor` on Darwin (`cli/held_ir.hero`'s `loaded`). Its note names the routes for work done once: a door the
program calls once, or a `constructor` or `destructor` in a header one unit alone reads.

**Refused since 2026-12-08, defect 3178**: a name a header of the program's own defines with external linkage
that the link also finds in the C library or the runtime, told `ffi_defined_twice` before the program's link,
the definition's file and line, the modules and the file the link finds the name in named (`cli/replaced.hero`).
Which names the link finds is the link's answer: a probe object referencing each such name is linked in the
program's place with the runtime, the platform layer and the platform's libraries, the program's own libraries
left out and unresolved names allowed, and the link's map or trace names each one's supplier. Until then
`putchar` defined beside a door built at exit 0 and the runtime's line ends reached it, and the runtime's own
`hero_print_end` was `internal error: linking failed` at exit 2.

**Corrected 2026-12-08, defect 3193**: *an external one replaces the library's for the whole program* is false of a
definition clang gives `weak` linkage. Beside a name the C library defines, this Mac's loader ran the library's
`putchar` for every use, the door's call and the runtime's line ends, and read the library's `optind`, while ELF's
link (GNU ld, lld) put the program's in their place and lld-link took either by the order it read the objects and
the import library; one clang also makes `hidden` this Mac's link put in the library's place, as ELF's does.
Beside the runtime's own, every link put the runtime's in the header's place, the door's calls included, without a
word. Still refused, a weak definition is told as the links read it, its linkage read from the list's LLVM text
(`cli/defined_weak.hero`), never from the header's.

**Corrected 2026-12-08, defect 3195**: the same sentence is false of a `selectany` or a `common` definition. Beside a
name the C library defines, this Mac's loader read the library's `selectany` `optind` where ELF's link and lld-link
read the program's, and GNU ld read the library's `opterr` where the program's was `common`, which this Mac's link,
lld and lld-link kept; beside the runtime's own, every link took the runtime's `common` object, and lld-link refused a
`selectany` one beside it, *duplicate symbol*, where this Mac's link and ELF's took the runtime's. Each is told as the
links read it (`cli/replaced_words.hero`), its linkage read beside `weak`.

**Corrected 2026-12-08, defect 3197**: *for the whole program* is false of the runtime's uses where its object does not
call the name through the link. Built at `-O2` on glibc (the `heroes-linux-gtk` image), defect 3178's `putchar`
program printed its line ends: glibc's `<bits/stdio.h>` makes `putchar` an inline `putc` once the compile optimises,
and the runtime's object then holds no `putchar` (`nm`: `U putc`). The refusal tells the runtime's uses only where the
object this round compiled refers to the name (`cli/runtime_refers.hero`), and every use the link resolves otherwise.

**Corrected 2026-12-08, defect 3178's six sanitizer cases** (round 268's gate): *that the link also finds in the C
library or the runtime* refused a name the link finds only as a hook its libraries offer. AddressSanitizer's runtime
defines `__asan_default_options` weak so that a program defines it to set the sanitizer's options, which the runtime
then read on this Mac and in the `heroes-linux-arm64` image; six `run` cases defining it stopped building at
`--sanitize`. A name every definition of which the files the probe link read hold is weak, the supplier's among them, is
not refused: each file is listed by `nm`, `nm -m` on Darwin, and an ELF shared file's definition counts as strong
whatever its binding, since glibc's loader binds a weak one as any other and `libc.so.6` exports `puts` and `write`
weak (`cli/hook_offered.hero`). A strong definition anywhere on the link is refused as before, `puts` and `malloc` at
`--sanitize` on Linux among them, which the sanitizer's archive defines weak beside glibc's. On Windows, whose map
names a library and not a file, every name is told as before; unrun on the box.

**Corrected 2026-12-09, defect 3205**: *is not refused* is false of a definition that takes nothing of the hook: one
declared `static`, whose internal linkage no use of another file reaches on any platform, and one clang makes `hidden`
where the library the link took the name from is one the loader binds at run time, a Mach-O library or its stub, an
ELF shared file, a DLL (`hook_offered.loaded`), since the loader binds the library's own uses of the name to a
definition the program exports. A door's `static` or `hidden` `__asan_default_options` built `--sanitize` on this Mac
and the sanitizer's dylib read none of its options (lane b-fix3, 2026-12-08; one line of output against 36 without
either, 2026-12-09), while in the `heroes-linux-arm64` image, the sanitizer an archive the link puts in the program's
own file, the hidden one was read, and from a shared library it was not (C, Debian clang 22.1.8). Such a definition is
told `ffi_defined_twice`, the library named, its linkage and visibility read from the list's LLVM text compiled with
`-femit-all-decls` (`cli/hook_taken.hero`), a header's `static` definitions asked of the probe link for this question
alone; an archive's hook builds where it is defined `hidden`. An ELF shared file offers no hook (its definitions count as
strong, above), so a hidden definition of its name is refused in defect 3178's words, which are true of it: the
program's link puts it in the place of every use it resolves.

**Corrected 2026-12-09, defect 3212**: defect 3175's *a declaration ... that the code of two units holds ... is refused*
was false of one the C library's own header makes, and defect 3178's refusal and panel 202's C2 read such a definition as
the program's. The Windows SDK's `ucrt/wchar.h` defines `_Avx2WmemEnabledWeakValue` `__declspec(selectany)` at its line
209, which every unit reaching it holds, the runtime's too, and `corecrt_stdio_config.h` gives
`__local_stdio_printf_options` a `static unsigned __int64 _OptionsStorage;` at its line 91, which every unit calling
`printf` holds by the SDK's design: 21 runs of round 268's CI on Windows refused correct programs, two modules
reaching `wchar.h` were refused on the box, and so were two calling `printf` once `held_text` read the SDK's paths
whole, which until then decoded LLVM's `\\` before two hex digits as one byte. A definition stands where clang's debug information puts it, its expansion
site, and one in a file clang enters as a system header (the line marker entering it carries the flag `3`) is the C
library's, refused by none of the three (`cli/library_defined.hero`). A header of the program's own is entered without
that flag, and stays refused past its own `#pragma GCC system_header`, whose markers carry it only after the pragma.

```c
/* sql_quote.h, beside the module whose group names it. sqlite3_mprintf is
 * variadic, so no group binds it: this door fixes its prototype and writes
 * its format as a literal. "%Q" is the text as an SQL literal, each ' doubled;
 * the result is SQLite's to free, NULL when it cannot allocate. */
#include <sqlite3.h>
static inline char *sql_quote(const char *text) {
    return sqlite3_mprintf("%Q", text);
}
```

```
extern "sql_quote.h" link "sqlite3"
    function sql_quote(text: cstr lent) -> cstr owned sqlite3_free
    function sqlite3_free(p: ptr)
```

Until 2026-12-07 this paragraph was *For C++ and awkward struct-passing, write a thin C shim*, how it was
compiled **undecided** (panel 036 having deferred `heroes cc` and a `compile "shim.c"` clause), its example a
`sqlite_shim.c` whose `hero_sqlite_open` wrapped `sqlite3_open`, which binds directly, and it said the shim
solved struct-passing by value, out-parameters and callbacks in one place and was the only realistic route to
C++ libraries; that sitting bound all three, and a C++ library through its C API, with no door. A function-like
macro needs no `.c` file at all: a `static inline` function in a header of the program's own reaches it and
compiles with the program's own unit (panel 185 R1); this sentence said *not for every macro* until 2026-10-02,
as if a macro needed none.

**A binding annotation vocabulary will eventually be needed**, because ownership has to cross the
boundary somehow. Three cases to cover: a pointer you *must* free (and with which function), a
borrowed pointer you must not touch, and a buffer that C takes ownership of. Do **not** use `@` for
these annotations (an earlier draft suggested `@owned`, before `@` was assigned to mutability).
Reserve a keyword. Until this exists, treat every `ptr` as opaque and free it explicitly through a
function of its library bound by `extern` (this said *through a shim function* until 2026-12-07, panel 268).

**A fourth case, which the three above do not name, landed first (panel 124, ratified 2026-09-09;
M-held-bytes).** All three reserved cases are about a pointer **C** made. The case that closed
defect 024 is bytes **Heroes** made and **Heroes** frees, which C may read for as long as the
program says: `x: cstr @ s.lease()` is a COPY of the bytes, `end_lease(@x)` frees it and empties
the cell. It is the mirror of `owned` — C's pointer on Heroes' schedule against Heroes' bytes on
C's reach — and it entered on §1.12 rather than on Principle 0, because the sitting measured that
no declaration-site mark can express retention at all: `sqlite3.h:4888` puts the decision in the
**fifth argument** of one declaration, `curl_easy_setopt` in its second, and 0 of 71 `cstr`
parameters in this tree are decidable from a header. **Four constraints bind the spelling** (panel
124 R3 to R6, panel 125): it is a copy and never a pin, since a pin would alias `.cstr()` and a
copy-on-write mutation would rewrite what C reads; the release is written by the author and never
inferred, since an inferred release is the escape analysis panel 122 refused; the pointer lives in
the one cell the release empties, so the cell's name stands only as an argument of a call and takes
no other write; and a lease nobody ends is a panic that accuses the **program**, on its own counter,
because the block counter's message says *this is a compiler bug* and here it would not be.

**A FIFTH SHAPE, 2026-09-21, panel 172, and the third reserved case does not cover it.** *A buffer
that C takes ownership of* is, by the gloss above, a pointer **C** made; defect 070 is the fourth
case's memory reaching the third case's word — **bytes Heroes made, handed to a C function that
frees them**. Measured: `check` 0, `build` 0, the program dies inside the call with an empty stderr
and an exit code that is SIGTRAP or SIGABRT by the allocator's path, and `--sanitize` says
*attempting free on address which was not `malloc()`-ed*. The language's own report, *panic: 1
lease(s) never ended*, is correct and never prints, because C's `free` aborts before `main`
returns. The sitting measured that no word on a parameter reaches it — three of its seven shapes
free the lease through a function with no pointer parameter — and that the runtime can: a signal
handler on the mechanism `runtime/parts/stack.c` already installs, reading the live-lease balance
`runtime/parts/alloc.c` already keeps, names the lease at the crash, 0 to 250 bytes on the filed
reproducer. So the fifth shape's instrument is the RUNTIME's report and not a declaration, Part 6's
row on a mark no handle reaches stands, and the correct spelling when C must own the bytes is the
one `docs/measurements/037-the-give-away-case-was-writable-the-moment-the-callback-was.md` measured:
the program allocates through the header's own allocator and hands the disposer over.
`docs/panel/172-the-report-comes-from-the-crash-and-not-from-the-declaration.md`.

**FFI callbacks are `ptr` until a C-width type vocabulary exists** (panel 013, verified by
compiling against the real headers). §4.13's function type is a Heroes-internal feature and must
never be presented as the FFI callback spelling: Heroes' `i64` is `int64_t` while every real
callback takes C `i64` and `const` pointers, so a *typed* callback is a hard clang error —
`qsort`, `sqlite3_exec`, `sqlite3_busy_handler` and all six raylib callback typedefs fail, 9 out of
9. `cb: ptr` compiles, links and runs (SQLite needs no shim). What the boundary lacks is `c_int`
and `const`, not a marker — see Part 7 item 10. Two things stay forbidden meanwhile: the emitter
must never insert a cast from `ptr` to a header's function-pointer type (it compiles clean and
silently calls the wrong callback — the exact silent-wrong-answer class this language exists to
kill), and `-pedantic-errors` waits until callbacks have a typed route.

**Three of those sentences expired on 2026-09-05 and they are corrected here rather than deleted,
because each was true when it was measured** (panel 111 R4 landed the typed route; panel 112
measured what it left). **"9 out of 9" is now 8**: `sqlite3_busy_handler` binds typed and runs at
exit 0, as do `atexit` and `pthread_create` — three of the nine, measured with the seed compiler.
**"What the boundary lacks is `c_int` and `const`" is measurably the wrong noun**: over
`sqlite3.h`'s own 106 callback signatures, a `const` spelling unlocks **1** and a spelling for a
pointer to a header's struct unlocks **64**; the full ordering is Part 8 wart 19, and panel 112
refused the `const` vocabulary on four independent grounds. And **the `-pedantic-errors` clause has
had its condition met**: callbacks have a typed route as of R4, so the flag stops waiting. It lands
narrowly, inside the probe block, because `cb: ptr` in the sentence above is now the shape that
lets `atexit(f: ptr)` take `nullptr`, compile, and **exit 139** — the typed route made the right
spelling legal and left the wrong one legal beside it, which is half a repair.

**What does NOT change**: the cast prohibition, which two seats re-earned by running it — under
this project's own fourteen flags a mismatched function-pointer cast is zero diagnostics, exit 0,
and an arbitrary permutation, with `-fsanitize=function` absent from `--sanitize` and
`-Wcast-function-type-strict` absent from the fourteen.

**Provenance of the mechanism:** Nim's `importc` pragma (`{.importc, header: "sqlite3.h".}`) — the
cheapest FFI mechanism that exists, and it works *only* because the backend is C. An earlier
revision of this document called it "the design to steal from if the backend ever changes to C
emission" and "the single strongest argument for the C backend"; the backend changed (panel 001),
and it was stolen.

**Acceptance tests for the FFI, in order of increasing ambition.** Each one is a real milestone, and
the first is the one that proves the project's premise:

1. **`printf` and `puts`** — proves the ABI works at all, including variadics on Apple ARM64. Since
   2026-11-10 (panel 243's R1, ratified 2026-11-11) a binding passes nothing by value past a header's `...`,
   so the variadic call is clang's, inside a door of the program's own header with its format
   literal there; the rung proves that call's ABI as it did a direct one's.
2. **`libm`** — `sqrt`, `sin`, `pow`. Proves `f64` passing in floating-point registers.
3. **SQLite** — open a database, run a query, read a result, close. Pure C, clean header, immediate
   value. **If this works without you having written a standard library, the architecture holds.**
4. **libcurl** — fetch a URL (author instruction, 2026-08-12). It is the rung that tests what the
   others do not: `curl_easy_setopt` is **variadic**, which is where Apple ARM64 passes arguments on
   the stack rather than in registers, and `CURLOPT_WRITEFUNCTION` is a callback, which §4.19 fixes
   at `ptr` until a C-width type vocabulary exists. **Since 2026-11-10** (panel 243's R1,
   ratified 2026-11-11) the rung tests a door: `examples/curl` binds `net_set_url`, a function of a new name
   in its own `curl_bound.h` that calls `curl_easy_setopt` with the option written there, since a
   binding passes nothing by value past `...`, a callback's `ptr` included; the variadic call, and
   its arguments on the stack, are clang's against libcurl's prototype.
5. **raylib** — opens a window and draws. Proves the toolchain handles a library with real struct
   passing and framework linking on macOS, and it is disproportionately motivating to see. Measured
   before it was needed: the homebrew **dylib** links with `-I`/`-L` and **no framework at all**;
   the static archive needs five. So what the group head lacks is **search paths**, not a framework
   keyword — and both are paths, validated not to begin with `-`, so the form stays closed rather
   than becoming an arbitrary-flag hole.

   **Both halves of that last sentence are now false, and panel 055 measured each.** The
   premise — *what the group head lacks is search paths* — expired when panel 050 landed
   `package` (spelled `pkgconfig` since panel 240) and rung 5 was climbed with it, measured,
   with no path in any program; the sentence went on reading as correct because the argument
   around it stayed valid, which is CLAUDE.md §11's class exactly. And the **validation rule is incomplete**: a `-` check
   cannot see a response file, because clang expands `@file` *before* it parses a single
   option. `clang -I "@two.rsp"` with `/tmp -DSMUGGLED=1` inside splices `-D SMUGGLED=1` onto
   the cc1 line and compiles — CVE-2018-6574's class through the one door the check does not
   cover. Panel 050's **allow-list** holds against it (a `.pc` answering `@…` is `ffi_pkgconfig`
   at exit 1) because it names what is permitted rather than what is forbidden; a rule phrased
   as *"not beginning with `-`"* does not. What panel 055 landed instead is the opposite of a
   path clause: an absolute path in a group head is **refused**, `machine_locked_path`, and the
   search path is the machine's own `CPATH`, `LIBRARY_PATH` or `PKG_CONFIG_PATH` — all three
   measured live, because `Command` inherits the environment.

   **`LIBRARY_PATH` measured false on Windows, 2026-10-03; corrected here 2026-10-04** (the
   author's *2a*, https://github.com/heroes-lang/heroes/issues/1618).
   On the Windows box, clang 23.1.1 driving `lld-link`, a library only in a side directory,
   built with `LIBRARY_PATH` naming that directory, stops at *could not open 'lp188.lib'*,
   exit 2, and `LIB` did no better; the compiler's own `--library <dir>` builds and prints 7,
   and `CPATH` works there (panel 188's compiler-engineer, its report's section 22.4; defect
   233). So the route `machine_locked_path` names for a library is `--library <dir>` since
   batch 8 (`113471ca`), the one `ffi_missing_library`'s note already gave. The rule, an
   absolute path refused, is unchanged; `PKG_CONFIG_PATH` on Windows is unrun.

   **The parenthesis above, *a `.pc` answering `@…` is `ffi_pkgconfig` at exit 1*, was false
   from panel 055 to defect 527's repair; corrected here 2026-10-09** (panel 198's R2,
   ratified that day; its completeness critic found it, its compiler-engineer re-measured
   it). The allow-list named its words and never judged what an admitted word's VALUE
   held. A `.pc` answering `-framework @<file>`, `-Wl,-framework,@<file>`, `-Wl,-rpath,@<file>`
   or the split `-Wl,-rpath -Wl,@<file>` had clang or the linker read the file's words as
   options, at exit 0: a map written on macOS and on Debian 13, and a linker the file named
   run during the build; `-I@<file>` joined was not expanded, and `-l:<file>`, a word that
   names a file, passed through the `-l` prefix. Since the repair every admitted word's
   value is judged as a value in every slot, joined or as the next word: not empty, not
   beginning with `-` or `@`, and for `-l` not beginning with `:`
   (`compiler/cli/pkgconfig_words.hero`, `is_value`), and an `@` inside a path stays a
   letter of it. So the parenthesis holds again: on this Mac each of those doors, and
   `-isystem @<file>` and `-I@<file>`, is `ffi_pkgconfig` at exit 1 and leaves no file.

   **A header the compiler's own C reads is the library's or the runtime's, never a file of a
   folder the build names** (panel 237, ratified 2026-11-08; defect 2333). The folders a build
   names, the program's own, each `--include` and each `pkg-config` answers for a library, are
   searched before the system's, so a `stdint.h` beside `main.hero` that read the real one with
   `#include_next` and redefined `__builtin_add_overflow` made an `i64` sum past the top print
   `-9223372036854775808` at exit 0, where §1.12 promises an abort. Before any probe compiles,
   one `clang -v -M` lists what the runtime's opening reads, and one file of the library's lying
   in a named folder refuses the build, `shadowed_header`, exit 1, at the program's first byte,
   the message naming the file and the header it stands in for, the note the folder, **who named
   it** (the program's own folder, `--include`, `pkg-config`'s answer by its library, the variable by its
   name) and the repairs its folder allows: for the program's own folder or `--include`, rename
   the file or move it (panel 237's R3); for a folder `pkg-config` names for a library, another
   copy through `PKG_CONFIG_PATH` or the library named by `link` (panel 243's R2); for a fetched
   package's folder, the package's author asked or a copy developed through a `path` entry (defect
   2458); for a quoted include, its path from the includer's folder (R3). It carries no `Fix`:
   every repair is the author's choice between files and spellings, none a `certain` edit of the
   `.hero` file. A file standing in for C itself is undefined behaviour (ISO C, N1570 §7.1.2p3,
   and CERT C's PRE04-C), so the refusal rests on C, and its one list, the C11 and POSIX.1 names a
   library's folder may not hold (R2), is the two standards' own; no reorder of the search
   replaces it, each reorder measured refusing a correct program or reading the wrong ABI (panel
   237's R1). Until 2026-11-10 this paragraph said *the two repairs, rename it or move it*, *which
   no edit of a `.hero` file writes* and *not on a list of names*, each false since panel 243's R2
   and R3 landed (lane b30-shadow's report).

   **Its reach is every folder a build reads a library header from** (panel 237's R2). The
   same run lists the program's groups after the opening, with who included each file (`-H`),
   so a library header only a group's header reaches is judged too (defect 2343): a named
   folder's file is refused where a platform or runtime header includes it, or where a platform
   folder holds a file of its name, unless the folder is one only a `pkg-config` answer of the
   build names, a file named like a C11 or POSIX.1-2024 header refused even there, from the two
   standards' lists (panel 243's R2, ratified 2026-11-11, defect 2428), a file a header only asks after
   with `__has_include` judged alike; the header a group names is the program's own, read from
   where the program put it, even one named like the library's; and a file a header of a named
   folder includes in quotes is its own where that spelling, read from the header's own folder,
   names it, or where it is the header's sibling named as the search names it, unless a platform or
   runtime header includes it as well, which the listing shows even where a guard skips that
   second open (`-fshow-skipped-includes`), every includer of a file judged and not only its first
   open (panel 243's R3, ratified 2026-11-11, defect 2447); a quoted include found only through the search
   is refused as the angle form is, its note offering the path from the includer's folder; where `#include <util.h>` meaning the program's
   `util.h` is refused, its note naming the quoted form, the angle form asking the system's places
   for a name the platform holds. Until 2026-11-10 this sentence said *a platform folder holds a
   file of its name* with no exception and *a header's own sibling included in quotes is its own*,
   which refused a `pkg-config` folder's own headers and a quoted include found from its
   includer's folder that is not a sibling; and the coordinator's first wording that day, *the
   folder is not one a `pkg-config` answer of the build names* and *a file under the program's own
   folder ... is its own, however clang finds it*, said more than the landing does (lane
   b30-shadow's report: a folder the program's own folder or `--include` also names is judged as
   theirs, and a quoted spelling found only through the search, its shape `e2`, is refused, the
   batch's recommended answer). **The environment is a named folder** (defect 2344): panel 055 made
   `CPATH` the machine's own way to name a header folder, so the folders and words the
   environment hands clang are read from clang's own answer, the `-cc1` job of the `-###` the
   build already asks and of the listing's `-v`, with clang's reading of empty elements and
   separators; a folder `CPATH`, `C_INCLUDE_PATH` or `CCC_OVERRIDE_OPTIONS` adds, `.` from an
   empty element included, counts as named, its note naming the variable; a file it has every
   clang read first (`-include`, `-imacros`) is refused, and a `-D` or `-U` of a name the guard
   keeps is refused under `shadowed_macro`, both before the runtime compiles; every other edit,
   a linker's or a warning's, goes through. Clearing `CPATH` for clang is refused (the
   ffi-pragmatist's veto): the compiler's own `machine_locked_path` note sends a GNU readline
   binding there, and with the variable cleared it read libedit's header at exit 0.

   **A `pkgconfig` answer's `-D` or `-U` of a name the guard keeps is `ffi_pkgconfig`, exit 1** (the same
   sitting's item 2). A group's header is read between `heroes_guard_open.h` and
   `heroes_guard_close.h`, which give back at the close every name the compiler's C writes; a
   `-D` stands before every header and every guard, so nothing undoes it, and a `.pc` answering
   `-D__builtin_add_overflow(a,b,r)=((*(r)=(a)+(b)),0)` gave the same sum at exit 0. The names
   are `emit/guarded_names.hero`'s: the words the runtime's and the library's standard headers
   write, and the names C reserves that the compiler's C writes; the compiler's own
   `-D_USE_MATH_DEFINES` and `-D_CRT_SECURE_NO_WARNINGS` are none of them. Its notes say its own
   reason and a repair that keeps the library's folders, never the allow-list's (defect 2348).


### 4.20 The runtime, in C

A few hundred lines, written once. It ships a header, **`heroes_runtime.h`, which generated C
includes — so clang type-checks every runtime call.** Contents:

- **A primitive that computes a length guards it before allocating** (panel 054, and
  normative rather than implementer's discretion). `hero_str_concat` guards its add,
  `hero_array_new` guards its product, and `hero_str_repeat` guards its multiply with a
  division — because the check that catches a length wrapping *negative* does not catch
  one wrapping *positive*, and the positive case allocates eight bytes and copies 2^64:
  exit 138, SIGBUS, no message. Rust shipped that class as CVE-2018-1000810. §1.12's
  robustness rule is the general statement; this is its one operational sentence for the
  runtime, so a new primitive does not have to rediscover it.
- the allocator (a wrapper over `malloc`) — and **a single point**, which is `runtime/parts/alloc.c`
  and has been since M-ffi-ladder. It was not before: the sentence below claimed one `malloc` and one
  `free` inside the `str` primitives while there were **eleven calls across five files**, and the
  claim went on reading as true because it was the design rather than the code. Two pairs, not one,
  and the split is the leak gate's: `hero_alloc_block`/`hero_release_block` count what the language
  owns, `hero_alloc`/`hero_release` do not, because a scratch buffer freed inside one runtime call is
  not a leak and counting it invites a report of one that is not. The old wording follows, since the
  reason it gave is still the reason: which today is literally one
  `malloc` and one `free`, both inside the `str` primitives. Not tidiness: Part 7.13's per-thread
  heaps need one place to change, and a second allocation site discovered later is a redesign.
- `incref` / `decref` — **behind a narrow, never-inlined boundary**, i.e. calls into this separately
  compiled unit, for the same forward reason: making the counter thread-local or atomic must be one
  edit, and inlined refcount arithmetic is not one edit.
- the `str` **value**, `{ptr, len}`, passed **by value** (16 bytes, two registers), with the
  refcount and an 8-byte magic word in a heap header immediately before the bytes — the earlier
  wording "(`ptr`, `len`, `refcount`)" cannot be read literally, because a by-value copy with an
  inline refcount diverges. **Always NUL-terminated** — allocate `len+1` so `.cstr()` is free with
  zero copies. (This is Zig's `[:0]u8` trick and it is the single highest-return decision in the
  string design.) By value **because of the FFI** (panel 021, measured): written as a pointer, the
  wrong `str`→`cstr` conversion compiles clean *with an explicit cast* and passes a refcount word
  to `sqlite3_open`; written by value it is `error: operand of type 'HeroStr' where arithmetic or
  pointer type is required` — inexpressible, which is what §4.19 promises. The magic word catches a
  `HeroStr` fabricated from a foreign pointer (`{sqlite3_column_text(…), n}`), which otherwise
  compiles with **zero warnings under `-Weverything`** and corrupts the bound library's heap with
  ASan silent.
- **A `str` holds any UTF-8, U+0000 included, and the C boundary refuses a NUL** (panel 192's R1,
  ratified 2026-10-05; defect 245). A file read whole, a `[u8]` read by `validated_bytes()` and a
  binding's own C returning bytes with their length each make one, and the compiler and the net
  hold one by design (a source holding a NUL, `git ls-files -z`). The free `.cstr()` stays free:
  the low bit of the header's magic word says the block holds a NUL, set where the block is made
  and carried by concatenation, repetition, a join and a slice that keeps the NUL, so the lend and
  the lease ask one bit and abort naming the byte, as a null `cstr` aborts, where C would read a
  shorter string than the program holds and a path cut at its NUL named **another file** (the
  ffi-pragmatist's probes: 19 of 29 doors changed, made, read or ran what the program never named).
  `read_file` and `write_file`, whose types promise a failure, take the `str` and answer one.
- `hero_str_from_bytes` / `hero_str_from_cstr`, which make an owning copy of a borrowed C
  pointer. Without them **no `extern function` may return `str`** and §4.19's ladder is unwritable
  at step 3 — "read a result" — because every C library returns strings as borrowed pointers.
- `hero_runtime_live` / `hero_runtime_check_leaks`: a live-block counter asserted at exit. It is
  the leak gate because AddressSanitizer is **not** one here — `detect_leaks is not supported on
  this platform` on Darwin arm64, measured, with a 999-block leak exiting 0 in silence. ASan and
  UBSan stay in the harness for use-after-free and double-free, which they do catch.
- the array: a heap header (`refcount`, `len`, `cap`, element descriptor) with elements in-line,
  `push`, and an aborting bounds check — representation fixed by the hand-written, ASan-verified
  spike `tools/spike/04-variant.c` (out of the tree since 2026-10-25, read at `a126f7a60`)
  before any compiler code existed. **A record is a C struct by
  value and a variant a tagged union by value** (panel 022, confirming that spike rather than
  overturning it: its `h_Expr` was already a tagged union, and the only refcounted header in it was
  the array's). So `str`, `[T]` and `{K: V}` are the only reference-counted things in the language,
  and a recursive type is finite because its recursion passes through `[T]` — measured at 16 bytes
  and two heap blocks for the appendix's five-node tree, against 8+24-per-node and seven blocks
  boxed. `HeroDesc.copy` is **shallow plus incref**: COW is what makes a deep copy unnecessary, and
  the spike's own expected output changed with this decision.
- **A `T?` is a by-value struct, 40 bytes while `T` fits in 32**, because a `Failure` is two `str`s
  and the union takes the larger side — so `m[k]` returns through memory rather than in registers
  (measured on AAPCS64). Past 32 bytes `T` wins: `sizeof(Big?)` is 48 for a 40-byte record, which
  panel 023's ffi-pragmatist measured while compiling something else, correcting "40 bytes for every
  `T`" — the shape of claim that is easy to write and false at one boundary. Being by value also
  makes a `T?` **transparent** to §3.1's containment edge: `record R { next: R? }` has no size.
  Stated here because it was inherited rather than decided for two milestones. Rust polices the same
  largest-case tax with two lints, `result_large_err`'s default threshold being 128 bytes.
- the map (hash table; **fixed seed** — iteration determinism is a fixpoint requirement, panel 006)
- copy-on-write checks in the mutation primitives
- `panic` with a message; `hero_unreachable` for type-system-proven-unreachable points
- `join` / `Builder` for string building
- `print`'s monomorphic entry points (`hero_print_int`, …) — the surface contract is panel 006

**Per-type functions are generated by the compiler, not written in the runtime.** Four rules,
each of which panel 022 found by compiling rather than by reading: `eq` and `hash` walk **fields**,
never bytes (`record Flag { n: i64, on: bool }` carries 7 padding bytes, so two `==`-equal records
hash differently under `memcmp` with no warning and no sanitiser report); `hash` is generated for
**every** type and is never null (a call through a null one is `SEGV on unknown address 0x0, pc 0x0`
— no type name, no source line); a **payload-free variant case is omitted from the union**, because
C11 has no empty struct; and the set of types to generate for is a **reachability worklist**, not a
walk over the interned arena, because an unused descriptor is `-Wunused-const-variable` under §3.1's
own flag set. C has no copy
constructors, destructors, or generic comparison, but §4.3 demands structural `==` recursively and
§4.10 demands value-semantics copies and drops. So the **type-descriptor pass** (Part 5) generates
`h_T_copy` / `h_T_drop` / `h_T_eq` / `h_T_hash` for every reachable type, as plain
C the runtime calls through per-type descriptors. The alternative — a type-erased `void*` runtime —
would void the "clang type-checks every call" property, and is rejected.

`hash` is generated for **every** type and is never null, including types no map is keyed by:
Go's cheaper rule (emit it only for map-key types) reintroduces a null function pointer, and a call
through one is `SEGV on unknown address 0x0, pc 0x0` with no type name and no source line (panel 022).

**The descriptor has five members and gains no sixth** (panel 027). The proposal that would have —
a `cmp`, so `sort` could order every type — was vetoed on evidence rather than taste: C11 6.7.9p21
zero-fills a short initialiser list, so every existing descriptor would silently carry `cmp = NULL`
under this project's own flag set, and the call is the same `SEGV` the paragraph above exists to
prevent. `-Wextra` sees it and `FLAGS` does not; `-Werror=missing-field-initializers` is blind to the
designated form; and `_Static_assert(HERO_RUNTIME_ABI == N)` does **not** catch it, because a stale
`.o` against a new header links at exit 0. Adding a *function* to this ABI is self-guarding — an
undefined symbol at link — while adding a *struct field* is not, and that asymmetry is the rule for
every future addition here. An operation on `T` that the descriptor does not carry is passed as a
parameter (§4.12), which is also what the bootstrap's own four sorts need.

Compile to a `.o` once, cache it, and always link it.

The consolidated built-in inventory (Tier 1 in C, Tier 2 in Heroes) is Principle 0's library
closure list (§1.0): `print`, `len`, `push`, `slice`, `chars`, `keys`, `sort`, `join`/`Builder`,
`to_i64`/`to_f64`/`to_str`, `panic`, plus `map`/`filter`/`fold`/`find`/`any`/`all`/`range` in
Heroes.

---

## Part 5 — Core versus sugar

**This distinction determines the size of your compiler. Respect it.**

### The core: seven constructs

1. Bind a name (immutable, or a mutable cell)
2. Define a function; call a function
3. Construct a product (record); read a field
4. Construct a sum (variant); destructure with `match`
5. Loop; `break`; `continue`
6. `return`
7. Primitive operations

Only these need implementing in the type checker *and* the lowering *and* the backend.

Two passes sit between type checking and emission, and they are **core obligations, not details**
(panel 000, compiler-engineering review — "where this project would actually stall"):

- **The type-descriptor pass** generates `copy`/`drop`/`eq`/`hash` per reachable type (§4.20) —
  C has none of them and §4.3/§4.10 require all of them.
- **The ownership pass** is the first **IR→IR** pass (amended at M-strings-ownership, panel 021: "during lowering"
  was the original wording, and a separate pass is what makes `--dump-ir` show the result and keeps
  the emitter a printer). It inserts `incref`/`decref` as *real instructions* — Swift's SIL is the
  precedent, and LLVM D92808 records what happens when refcount pairing lives only in the backend:
  passes separate the calls from their markers. `cow_check` joins them at **M-value-aggregates**, where `push`
  gives it a call site; at M-strings-ownership it would have none, and an instruction nothing emits is an arm that
  rots. **Six rules, each with a compiled counterexample** (panel 021 R2 gave five; the sixth is
  `compiler/ir/own.hero`'s, found by running it): a plain parameter is *borrowed* and excluded
  from the sweep, which covers local and synthetic slots only; an `@` parameter is *moved in and
  moved out*, its copy-out replacing the decref; a store increfs the new value before decrefing
  the old, which it loads from the slot first (an indexed store hands the old element to the
  runtime to release instead); a returned value is increfed before the sweep; an owning
  temporary, one whose defining op allocates, is **moved into a synthetic slot of its own, in the
  block that defines it**, so nothing is owned by a temporary past its own instruction and every
  release is a slot's; and an aggregate constructor retains every counted field it captures.
  Refcounted local and synthetic slots are **zero-initialised** in the prologue so cleanup is
  unconditional (clang's ARC specification licenses exactly this for `__strong` locals; rustc's
  `ElaborateDrops` does the alternative and then optimises it into the same thing), with
  `ptr == NULL` as the one non-value that every runtime entry point rejects: the store's load of
  the old value reads each such slot before its first store, and the sweep releases it whether
  the path that stored it ran or not. An `@` parameter has no slot in C to zero, since panel
  196's R1: the body reaches the caller's place through its pointer. A temporary is never
  initialised: its one definition
  precedes every read of it on every path, which the verifier proves between blocks and within
  one, and the C writes it whole, so `-Werror=uninitialized` goes on checking it. **Every way out
  of a function that has two or more**, a `return`, the early return a `?` lowers to and the edge
  that falls off the end, stores what it returns into the function's return slot and jumps to the
  function's one exit block, which performs the `@` copy-out (the IR's point the place is the
  caller's again, which writes no C since panel 196's R1), retains what it returns and releases
  every local and synthetic slot (§4.8: "copy-out happens always"). The return slot only borrows,
  so a store into it retains nothing and the exit does not release it. A function with one way out
  does all of this in the block that returns. `break`, `continue` and a `match`'s arms are jumps
  inside the function and release nothing, and a panic (`hero_panic` and its kin, `_Noreturn`)
  aborts the process where it stands, releasing nothing and copying nothing out. The runtime
  cannot know where a scope ends; only lowering can.

  **AMENDED 2026-10-07 by panel 196's R1**
  (`docs/panel/196-an-argument-reaches-c-as-its-own-place-one-element-unless-an-extent-is-stated-and-a-buffer-c-fills-is-lent-and-guarded.md`):
  the paragraph read *"An `@` parameter's slot is not zeroed, because its copy-in writes it
  before the first block"*, true of panel 020's lowering, which declared the slot and copied the
  caller's place into it; since R1 the slot is the caller's place through its pointer, and there
  is nothing to declare or to copy in.

  **AMENDED 2026-09-28 by panel 182**
  (`docs/panel/182-a-value-is-never-zeroed-a-slot-is-and-a-definition-is-whole.md`), and what
  the paragraph said is kept here, because a public sentence that was false should say it was.
  It read *"an owning temporary [...] is decrefed at the end of its defining block, made safe by a
  checked invariant rather than by a liveness pass"*: that is the draft `own.hero` records as
  refuted within the hour, since `.must()`, `?`, `&&` and an `if` used as a value open a block in
  the middle of an expression, and the pass has moved the value into a slot ever since. It read
  *"Refcounted slots are zero-initialised"*, and the emitter also zeroed every refcounted
  temporary, 84,601 in the seed at `ee547b62`, every one written before any read or release
  (the sitting's four instruments at `28a75ca1`, and its critic's analyser again at `ee547b62`),
  and every `@` parameter's slot, 634, each written by its copy-in first; panel 021 R3 had
  licensed slots only. And it read *"The pass builds a cleanup-label chain per function so every
  exit edge (`return`, `?`, `break`, `continue`, `panic`, match fallthrough) releases live locals
  and performs `@` copy-out"*: read in the emitted C the same day, there is no chain. In a function
  with a `?`, a `break` in a `while`, an `assert`, a `.must()` and an `@` parameter, each of its
  two returning blocks carries its own copy-out and its own sweep of all ten slots, the `break` is
  a `goto` to the loop's exit, and the assert's and the `.must()`'s panics release nothing; in a
  second, with a `match` inside a `while` and a `continue`, each arm and the `continue` are a
  `goto` with no release, and the one returning block sweeps all eight. It said *five rules*, and
  `own.hero` states six.

  **AMENDED 2026-10-04 by panel 190**
  (`docs/panel/190-a-function-with-two-or-more-ways-out-leaves-by-one-exit-that-sweeps-once-its-return-slot-borrowing.md`,
  provisional, the author's ratification pending; its R6, the compiler-engineer's wording), landed
  at `441ce276` for defect 231. It read *"**Every block that returns**, a `return` and the early
  return a `?` lowers to, performs the `@` copy-out, retains what it returns, and releases every
  local and synthetic slot"*, and a function of many returns over many slots grew as their
  product: the sitting measured 481,201 releases for 402 returns over 1,200 slots, and the
  800-return shape not built at `-O2` on the Windows box, clang dead of memory. The merge is a pass
  of its own after lowering, `compiler/ir/exits.hero`, and `compiler/ir/one_exit.hero` holds the
  borrow, the one exit and the return type to it. One shape stays unmerged: a function with a
  result that falls off its end, which only a hole lets past the checker, and of which no binary
  is made.

### The sugar: erased on the way into the IR

| Sugar | Reduces to |
|---|---|
| `if` / `else if` / `else` | a two-way branch, and a join slot when it has a value |
| `for x in xs` | `while cond` with an index |
| `?` | a branch plus an early `return` |
| `.must()`, `.default()`, `.is_err()` | a branch on the `ok`/`err` tag |
| `T?` | a built-in variant with `ok` / `err` |
| `.variant` (leading dot) | fully-qualified variant, type from context |
| UFCS `x.f(y)` | `f(x, y)` |
| `test` | a zero-argument function, entered only by `heroes test` |
| `assert` | a branch plus `panic`, carrying the source text and both sides |
| named arguments | positional, after checking labels |
| record construction | one construction instruction, fields in declared order |
| generics | monomorphisation on the IR, after type checking (§4.12) |
| `range(a, b)` | library function |

Everything in this table is gone **in the IR**, and the erasure is inspectable with
`heroes build --dump-ir`, one golden per row. **All of it but one row is erased by lowering, on the
way in** — the exception is generics, which the row above says so itself: monomorphisation is a
*pass*, after type checking, so `Ty::Generic` is present in the IR until it runs (panel 029). The
sentence used to claim lowering erased everything, which its own table contradicted two lines
earlier; `heroes/src/ir/verify.rs` in the Rust bootstrap at `m-bootstrap-archive` had documented the exception informally, which is how a false sentence
survives — the truth was written somewhere nobody compares it against. Three rows used to say `match` where
they meant *a branch*: `match` is the surface's only destructuring construct, and the IR has no
`match` either — it has `switch` on a variant tag and `branch` on a `bool`.

*Amended by panel 019 (2026-08-04).* This section used to end "everything in this table should be
gone before the lowering stage sees the tree", which asks for a desugared tree the compiler does not
build. It would have cost ~450 lines (a second tree type, its printer, its tests) and invalidated two
dense side tables the frontend already produces — `Checked::expr_types` and `Resolved::uses`, both
indexed by `Ast::exprs`. GHC is the usual precedent cited for the extra tree, and it is precedent for
something else: what Core bought GHC was **Core Lint**, "an 100% independent check on the type
inference engine". Heroes buys the check without the tree — `ir::verify` runs on every lowered
function in tests.

---

## Part 6 — Rejected permanently

Do not add these. **Most violate locality, and most are also expensive to implement** — which is
why maximising locality satisfies two vertices of the triangle at once. *Most*, not each: the claim
used to read "each" and was false of four of its own rows. `Subtyping`, `Higher-kinded types,
dependent types`, `Coroutines` and `Metatables / dynamic dispatch` are refused on **cost alone** and
say so in their own reasons, which is a legitimate refusal — §1.1 makes simplicity the ceiling — and
was being contradicted by the sentence above them (corrected 2026-08-12, panel 039).

**A row here must be falsifiable by the compiler** (author decision 2026-08-12, from panel 039's
spec-warden). Every row must name the program or the compiler fact that would make it wrong, so a
reader can check it rather than trust it. The rule exists because of an asymmetry nothing else in
this project covers: Principle 0 (§1.0) is a burden on what **enters** the language, so a *permanent
rejection* was the one design act here subject to no burden of proof at all — the cheapest possible
way to make the most expensive kind of commitment. Panel 039 is what proved the rule has teeth
before it was written: a proposed row rejecting compile-time evaluation was refuted by the emitted C
of *every* Heroes program, each of which carries two `_Static_assert(__builtin_constant_p(…))`, and
the preamble's own "each" died the same afternoon. Where a row's falsifier is a program, it belongs
in `tests/golden/`; where it is a measurement, it belongs in `docs/measurements/`.

| Feature or tool | Why not |
|---|---|
| `null` | the billion-dollar mistake; retrofitting absence is what Kotlin and C# spent years on |
| Exceptions | invisible control flow; produces unhandled-path bugs that raise no compile error; unwinding across the C boundary is UB |
| Inheritance | understanding `this.save()` requires walking a class chain you cannot see |
| Operator overloading | `a + b` can do anything, defined elsewhere |
| Function overloading | which one runs depends on resolution you cannot see on the line |
| Macros | user code that expands into other code, or extends the syntax: the code you read is not the code that runs |
| Implicit conversions | `f(x)` works for an invisible reason |
| Global mutable state | meaning depends on ambient context |
| Shadowing | the model believes it refers to one variable and hits another |
| Global type inference (Hindley–Milner) | moves errors far from their cause |
| Subtyping | variance is the most expensive item in modern type systems |
| Higher-kinded types, dependent types | out of scale |
| Borrow checker | **unnecessary** — value semantics removes aliasing, so there is nothing to check. **That reason is false as written, corrected 2026-09-13 (panel 139) and the refusal stands on a narrower one.** §12 holds a refusal to a feature's standard, and the fact that would make this row wrong is now in the tree, measured twice: two copies of a record holding a `ptr` reach one C object (defect 030), and **one copy can `free` what every other copy holds, at exit 0 with zero diagnostics and `heap-use-after-free` under ASan** (defect 031). So value semantics removes aliasing **among the values this language owns**, and not among the addresses it borrows — which is precisely the territory a borrow checker patrols. The row survives on cost and on the founding constraint instead: §1.11 makes every real program reach C, a lifetime checker over foreign memory would need ownership facts **no C header carries** — `sqlite3_column_count` is not const-qualified, compiled at that sitting, so a mutating step and a pure read have the identical signature — and a checker guessing there would refuse 13 of 17 functions in the shipped SQLite binding, four of which mutate nothing. **The falsifier, restated so it can expire in its turn**: a header-derivable ownership signal, or an annotation a binding author writes once per function, that separates a call which invalidates a handle from one which reads it — with a measured refusal rate on `examples/` below the 13-of-17 above. Produce one and this row is a cost argument rather than a soundness one. **Confirmed as the home of defect 030's identity refusal at panel 145, 2026-09-13**: no form gives a copied `ptr` identity — a refcounted box breaks the ABI and an affine handle is core — and the spec § 3 sentence of that morning is the ruling. **And the falsifier above is closer than it reads**: the consume mark panel 145 priced for defect 031 refuses **2 of 17** functions in the shipped binding, below the 13 of 17 named here, so if that mark lands this row's ground moves from *unwritable from the headers* to *cost*, and the row must say so on that day. **It landed on 2026-09-13, and this is that day** (M-handle-verdict step 5): `consumes` on a C parameter, with the rule *a call that ends a value's life may not be handed one the caller borrowed*, **114 code lines**, refusing **2 of 17** — measured, not predicted, and the two are `closed(db: Db)` and `finalized(statement: Statement)`, both repaired by `@`. **So this row's ground is now COST and no longer soundness**, by its own words, and the cost is three things: the affine handle that would close the class rather than the call is core by §1.7 and every copy site in the checker; the mark **propagates**, 24 lines across `examples/ledger/` for two marks because `@` obliges every caller to hold a cell; and the signal can only come from the binding author, since panel 139 measured that no header-derived rule can separate a call that invalidates a handle from one that reads it. **What would move it again**: an alias rule that refuses `b: Holder @ a` when the record holds a `ptr`, priced and compiled — nobody has. **Corrected 2026-09-25 at panel 177, on the historian's precedent**: *nobody has* is false as written, because SPARK ships a move for every type holding a pointer, so what remains open here is the PRICE and not the possibility: an affine handle is core by §1.7 and touches every copy site in the checker, and panel 177 closed the copy's class at run time instead, with the poison and the dead set wart 20 now describes, leaving the price of the compile-time refusal as this row's open question. |
| Ruby-style metaprogramming (`method_missing`, `instance_eval`) | you cannot tell from the source what is callable; this is why LLMs err more on Rails/RSpec than on plain Ruby; and it requires runtime dispatch, i.e. an interpreter. **That last clause is about dispatch by name and does not carry to reflection over types**, which has its own row below and its own ground; panel 039's C4 row filed reflection here and panel 131 corrected it (2026-09-11) |
| Coroutines | require stack switching (`ucontext` or stack copying) — a step change in complexity. **Read again 2026-11-28 (panel 263, route (b''), built by lane bpp-land, ratification pending; the spec-warden's line of 2026-11-27, written for route (b))**: where route (b'') lands, the runtime switches to a stack of its own at a callback C calls, and back to C's at each C call it makes, for §1.12; that is no coroutine, and the row's ground narrows from the switch to what a coroutine adds over it, a suspension no call site shows and the scheduler that resumes it |
| Metatables / dynamic dispatch | boxing every value, which makes every C call require unbox-in/box-out — precisely the glue we refused to write |
| Run-time reflection (a value that carries its type and can be asked for its fields) | **the ground is layout, not interpretation** — Go is compiled and has `reflect`, so the Ruby row's clause does not carry here (panel 131, 2026-09-11, correcting panel 039's C4 row). A Heroes value cannot reach its own type: a descriptor is emitted **per translation unit** and **only for a type used as a container element**, `HERO_TU_QUIET static`, so a two-record program with no container emits none — and `strip -x` deletes the symbol while `dladdr` still returns success with the name at `NULL`, so a release build would report empty type names in silence. Putting the type **in the value** changes `sizeof` (raylib's `Vector2`: 8 bytes to 16), every `offsetof` (`y`: 4 to 12) and the **register class** of every call across the boundary — floats moving from `s0`/`s1` into `x1` — which is the unbox-in/box-out glue the row above refuses by name and §1.11 refused at level 3. Putting it in `HeroDesc` zero-fills **125** descriptors at exit 0 with zero warnings under this project's own flags, `hero_desc_map` among them, and reads `NULL` — §1.12. Rust shipped run-time reflection and **removed** it (RFC 0379, 2014-10-13) on the cost this row names, and `deriving` is what made it unnecessary. **The falsifier**: a natively compiled language whose field metadata is emitted only for the types a program asks about, with a measured binary-size delta under ~2% on a self-hosting compiler — RFC 0379 argued against *blanket* metadata and left that door open in its own words — **together with** a compiled `extern` record whose C layout is unchanged and a short descriptor that is a compile error rather than a silent zero-fill |
| User-defined annotations (tags a program invents and puts on a declaration, Java's shape) | **inert by construction, and the refusal is NOT that a user-defined set cannot be closed** — Java's annotations are type declarations that resolve, so an undeclared one does not compile, while Go's struct tags are strings whose `govet` check, added in the same 2011-06-29 commit that introduced the convention, still does not notice `jsn` for `json` fifteen years later (panel 131, 2026-09-11, correcting panel 114 R7's reading). In Heroes **nothing could read such a tag**: macros are refused above, there is no compile-time evaluation, closures are refused below, run-time reflection is refused in the row above, and CLAUDE.md §10 forbids a second binary. So a general mechanism would make the six contextual words §4.19 already has cheaper to write and **impossible to check** — `owned sqlite3_free` would become a string the compiler stores, where today `owned sqlite3_notafunction` is `error[unknown_freer]` with two notes naming the repair. A tag nobody reads is a comment that looks like a guarantee, which is the one thing an FFI must never carry. **The falsifier**: name a reader — one consumer that exists in this tree, reads a tag the user invented, and turns an unlisted one into a compile error |
| Space application (`f x y`) | arity lives elsewhere |
| 1-based indexing | every FFI boundary becomes a silent off-by-one |
| Literate source (code inside a markdown document) | breaks editors, explodes tokens, noisy diffs. `heroes doc` generates the document instead — one direction only |
| Non-ASCII syntax | tokenises badly, untypeable on some layouts, encoding-fragile |
| Style-insensitive identifiers (Nim's `fooBar` ≡ `foo_bar`) | two spellings for one thing, against §4.15's "exactly one correct way"; for a model it is pure confusion |
| Private record fields | it is an *opaque type* wearing a field annotation's name: §4.9 makes field-named construction mandatory, so a hidden field makes the type unconstructible from outside, and §4.3's structural `==` compares a field the caller cannot name. The precedented form (Haskell 2010 §5.2, Ada 83) hides the **type**, never the field — and §4.20 makes a record a C struct by value, so a shim reads the "private" field at its offset anyway (panel 033) |
| Private variant cases | it forces `_` to be legal on a variant whose hidden case the reader may not see, so a line's legality depends on a declaration nobody may read — and §4.7 bans `_` on variants precisely to keep exhaustiveness meaning something. Rust shipped this (`priv` variants), deleted it in 2014 as rarely used, re-added it per-**type** as `#[non_exhaustive]` in 1.40, and documents the price as the loss of exhaustiveness checking (panel 033) |
| Symmetric variant syntax — one spelling for building a case and matching it, as ML, Haskell, OCaml and Rust are said to have | **refused because there is no asymmetry to restore** — Part 7 item 16 until panel 142, 2026-09-13. **Nothing in this language destructures**: a record pattern is refused by name (`error[expected_pattern]`, compiled), so *build by label, read by dot* is a uniform rule and a symmetric variant pattern would be the **first destructuring form**, owing `Point(x: a, y: b)` in patterns too or leaving a new asymmetry one level up. The proposal creates the thing it removes. **Its price is §4.5**: `.circle(r: r)` binds the field's own name and shadowing is an error, so either a reader invents a second name at every pattern — and the same arm compiles or not depending on what the enclosing function binds, a **non-local intermittent** error — or patterns are exempted and an arm **silently captures** an outer name, which is a new silent class in a language whose thesis is that plausible mistakes are compile errors. **The four cited ancestors are falsified for named fields**: Haskell's omission means ⊥ building and wildcard matching, Rust's `E::V { x }` is a use in one position and a binding in the other, OCaml patterns may omit where expressions may not, and ML has no named-field data constructors at all. **Swift went the other way deliberately** (SE-0155, modified 2017-04-20: *"requiring associated value labels would be unduly onerous"*), reaching this language's asymmetry with the symmetric option in front of it; where symmetry was kept — Erlang records, Python class patterns — the documented price is that one omission means two things. §1.7's subtraction is **zero**: the two spellings are two algorithms sharing a token shape, not two copies. And it costs tokens, **+12** at best and **+67** honestly stated. **The falsifier**: a measured Part 11 first-try rate at which readers get variant construction wrong above **15%**, or a decision to admit destructuring anywhere else in the language — at which point uniformity is gone and the case for one spelling returns with it |
| `private` on a top-level declaration, hiding it from every other module | **refused because its own hinge expired and its ancestry is for another form** — Part 7 item 14 until panel 141, 2026-09-13, where it was costed a second time and no seat supported the costed form. Panel 033 deferred it in 2026-08-12 on *"one whole-program translation unit gives visibility no linkage consequence"*, and **M-separate-compilation landed 2026-08-26**: the compiler emits 157 translation units and a never-called helper takes external linkage. The premise is gone and the conclusion survives anyway, because reachability pruning already leaves a neighbouring unit zero prototypes for that helper — so what the keyword adds is `static`, which is performance, a Part 2 non-goal. §1.7's subtraction is **zero**; the cost is ~90-110 lines in 9-10 files, re-priced against `partial`, the identical shape, measured at 100 lines across 24 files. **The ancestry cited for it is for a different form**: Modula-2, Oberon, Nim, Go, Zig and Erlang all default to hidden and **none marks hiding** — four mark exporting on the declaration, one uses a list, one uses the name — so a `private` keyword on a default-visible language has no ancestor in that set; and both reversal citations are wrong as cited, Rust RFC 0001 being about struct fields. **The direction was left to a count and the count cannot decide**: three methods read 49.5%, 50% and 50% private-able of 1868 declarations, where the 42% of 2026-08 was another method on a pre-port tree in another language. **The falsifier**: M-selfhost-probe reporting a blockage that needs visibility · a measured Part 11 effect · a `build/tu-*` symbol collision the mangler cannot prevent · or a demonstration that `static` on private definitions closes a **robustness** class (§1.12) rather than a performance one, which outranks compiler size and would be funded at once. What returns instead is a rule with no keyword, named under Part 7 item 14 |
| A `raw` module, where every operation that breaks the language's guarantees would live, so a file is dangerous only by importing it (Oberon's `SYSTEM`, Modula-3's `UNSAFE`) | **refused because this document had already ruled against its premise, in this document** — Part 7 item 11 until panel 140, 2026-09-13. §4.10 names the exception in so many words, *"§4.19's `ptr`/`cstr` sits outside the guarantee"*, while Part 9 says everything breaking the guarantees goes in `raw`, **pointers first**; §1.11 decided between them before either was written, because a language with no standard library puts a pointer in **every** binding and a mark every binding carries carries no information. Measured: **56** extern declarations mention `ptr` across 37 files, while `ptr` escapes a group in a program's type position **11 times in 2 files**. **Re-measured 2026-09-14 at panel 146: the escape figure is now ZERO** — the 11 reproduces exactly at `00fb6c01`, the handle form took nine of them and the narrowing of `@tail` to `cstr` took the last two, so this refusal is stronger than when it was written and the row says so. The declaration figure is corrected as a **question**: its unit measures 58 across 24 files at that commit and 38 across 24 today, so the sentence's two halves were counted with different rulers and neither was written down (Part 9's own restatement of this row carries the full re-measurement). §1.7's subtraction is **zero** — the region deletes nothing, since the FFI keeps `ptr` in the core — and what it would add is core by §1.7's own test: `use X` resolves to a file on disk, so a qualified, conditional pseudo-module is a third kind of name the resolver has never had, ~100 lines across seven sites with **five of them already at their stop-on-growth ceiling**, while the operations themselves are reachable as Tier-1 builtins at **3 files**. The reader's seat found the sharper objection: `raw.load_u8` would **remove** a guarantee rather than fence a danger, since the same read through `[u8]` **aborts** at §4.13's bounds rule. And the language already implements the principle **better than the module would**: `cstr_in_a_record` and `pointer_element` confine by declaration rather than by import, cannot be renamed away as `use raw as x` could, and reach a `ptr` in a file with no `extern` group at all. **The falsifier**: a program on the §1.0 closure list, or a §4.19 ladder binding, needing a load, a store or a cast that **cannot** be written as a declaration-level builtin — so that the import line does work no annotation can do |
| A variant's case as a value (`.product` alone, meaning the function that builds one) | **refused because the row's own justification names a parser this repository has never had** — Part 7 item 9 until panel 138, 2026-09-13, where every testable clause of it was measured false: the compiler's expression parser has been precedence climbing since the hour it was written, the `term`/`expression` pair is one example program written twice, the names that differ are three or four rather than two, and the unification the row promises **would not compile even with the feature granted**, because a function type cannot carry `@` and the sub-parser takes one. §1.7's subtraction is **zero**: a scan of every `.hero` in the tree for a function whose whole body is `return .case(...)` finds none in `compiler/` and none in `examples/`. The cost is core by §1.7's own test — a case lowers to a `.construct` shape, so **no C function exists whose address a case value could take**, and `compiler/emit/callback_guard.hero:77-82` indexes the thread guard **by declaration**, which a synthesised constructor has none of, so the guard cannot be attached (§1.12). Two files it must touch sit at exactly their DECIDED ceiling. The spelling also contradicts §4.5, which already makes `.plus` a value, so one bare form would mean a value or a nullary function depending on the expected type; and §4.3's *a function value compares as an address* would silently replace structural `==` for a stored case. Precedent runs against it: **OCaml refused for 25 years** and stalled on exactly this language's case — *"curried, tupled, or labelled"* — **Swift ships it and drops the labels** (SE-0111 forbids them in a function type) where this draft keeps them, and **Scala 3 un-shipped it and recommends the hand-written wrapper**. **The falsifier**: a corpus program where a variant constructor must be chosen at run time from data that is not itself a variant case already in scope, so no exhaustive `match` can dispatch it — **or** three or more one-line constructor wrappers passed as values in `compiler/` itself, which reads zero today. What returns instead is `Expr::product` on the `::` operator, named under Part 7 item 9 |
| Traits / interfaces (a named set of functions a type supplies, and a generic constrained to types that supply it) | **refused because the hole it fills is two operations wide and the corpus wants one of them** — Part 7 item 8 until panel 137, 2026-09-13. Measured that day, eight cases compiled: a generic needing two operations on one type parameter works, `==` on a type parameter over a user record works, a `{A: i64}` map key works, a recursive generic works, and a **cross-module generic `sort_by` works** — because §4.12's generics are unconstrained and §4.8's top-level functions are values, so the operation is passed explicitly. Only `<` on a type parameter, `sort([A])` and `print`/`to_str` on one are refused, and the reason is Part 5's descriptor pass, which generates `copy`, `drop`, `eq` and `hash` per reachable type and simply has no `ord` and no `show`. **The corpus does not want them**: all 26 `sort(` sites in `compiler/` sort `[str]` from `keys(m)` and **none** sorts a record; `compiler/` holds **zero** generic functions in 59,511 lines. The cost is **900-1400 lines**, two `DeclKind` arms against **219 enumeration sites in 53 modules**, and **coherence has no home** — `compiler/resolved.hero` keys names `{module: {name: decl}}` precisely because two modules may each declare `Point`, and `ir/mono.hero`'s `Instance` carries no witness field. §1.7's subtraction returns **zero**, and what the four hand-written sorts actually want is a library function: `sort_by` is the seventh row of a table that already ships six. The strongest argument for traits — coherence, the one-canonical-instance guarantee — **evaporates under unconstrained generics**, because no site exists at which a container calls a user operation behind the programmer's back. Precedent: C++ voted concepts in (2008) and out (2009), returning eleven years later deliberately minimal. **The falsifier**: a compiled program on the §1.0 closure list that a passed function cannot express — heterogeneous dispatch over a collection whose element types are unknown where it is built, shown not to be carriable by a variant — **or** a decision to admit constrained generics, the day of which makes the coherence argument live and reopens this row. **Corrected 2026-11-06** (panel 234's R13, ratified that day; issue 1154): the sentence on `sort_by` is withdrawn. Panel 137's adoption of `sort_by` into the library never met panel 097's condition 5, so a stable sort by a caller's order is a package's function and not a built-in, Rebel's `lists.sort_by` among them, a `use` binding a built-in's name being refused (feature 2299). Of the four hand-written sorts, `compiler/ir/verify.hero` and `compiler/resolve/cycles.hero` now call the built-in `sort`, `compiler/resolve/constant_body.hero` calls `stable.order` (defect 363), and one insertion sort remains, `compiler/modules.hero`'s, by a span's start, an `i64` key `stable.order` takes (read 2026-11-06). |
| Closures that capture | **refused on cost alone**, which this Part's own preamble licenses and §1.1 makes legitimate by making simplicity the ceiling — Part 7 item 1 until panel 119, 2026-09-08. **282 exhaustive-match arms in 74 of 190 modules**, five DECIDED file ceilings breached, no legal home for the parser, **+118 spec tokens** against 70 free with six removals priced and none admissible, and four **compiled** corruption classes at the C boundary. **The falsifier**: a program on the §1.0 closure list, or a measured Part 11 effect, that a named top-level function cannot express — *together with* a representation, written down and compiled, in which a capturing closure has one type per signature, lets the ownership pass decide release from the type alone with no runtime descriptor pointer, and keeps eight bytes at every `extern` position. The paragraph below the table carries the measurements, and the **capture-free** narrowing is named there as the form that returns |
| A releaser named on a HANDLE TYPE, fired at scope exit — `record Stmt tag sqlite3_stmt released sqlite3_finalize`, Vala's `free_function` in this language's spelling | **refused because ownership is a property of the CALL and not of the type, so the mark cannot know whether this handle was given or lent** (panel 147, 2026-09-14, M-cleanup-verdict; the census is `docs/measurements/030`). **This row refuses the AXIS and not the spelling**, which is why it is here rather than deferred: the same type is handed back owned by one C function and borrowed by another, and the ffi seat compiled it — `sqlite3_db_handle` gives a `sqlite3 *` the caller must not close, `borrowed == owned: true`, and with the release in place the program printed **0 rows where the table holds 3, exit 0, ASan silent**. `sqlite3_next_stmt` is the same shape, and it is the function the milestone's own census had used. The compiler seat cast the sitting's one formal veto from the other end: the single line the sweep would add, inserted by hand into the emitted C of the shipped binding's `opened()`, made the next statement answer **`rc = 21`** — `SQLITE_MISUSE`, the connection closed before its first use — at exit 0, with the sanitizer silent because the object is freed inside system libsqlite3 while a control in the same session fired `heap-use-after-free` at 134. **So the form trades a leak for a silent wrong answer**, which §1.12 and CLAUDE.md § Precedence rank 3 make a refusal rather than a price. The spec-warden measured the yield independently and it is **zero**: 22 of the 23 escaping paths acquire through a Heroes wrapper in another module, so the scope that acquires is not the scope that leaks, and the form's own *may not be returned or stored* would refuse the reference binding at `examples/ledger/db/sqlite.hero`'s `opened` and `prepared` — write the mark and the corpus stops compiling, omit it and nothing is checked, at +80 vendored tokens. **The rule was already written and three seats reached it the expensive way**: this document has placed an FFI lifetime fact four times and never once on a type — `owned` on a RESULT, `lease` on a DECLARATION'S INITIALISER, `consumes` on a PARAMETER POSITION, the `cstr` lend on an EXPRESSION'S POSITION — and CLAUDE.md §11's *a narrowing asks the value, never the world* settles it before any C is compiled. **Precedent is real and does not save it**: Vala ships exactly this, `free_function = "sqlite3_finalize"` on `sqlite3_stmt` in the GNOME binding, alive twenty years — and Vala pays for it with `owned`/`unowned` on every reference, which is the per-call fact this row says is missing, levied everywhere instead of where it is created. **The falsifier**: a rule, compiled, by which a type-keyed releaser is suppressed for a borrowed instance **without** the binding author marking the producing call — that is, a header-derivable signal separating a function that gives ownership from one that lends it. Panel 139 measured that no such signal exists in C headers (`sqlite3_column_count` is not const-qualified, so a mutating step and a pure read have the identical signature); produce one and this row becomes a cost argument. **What this row does NOT refuse**: a scope-bound release as such. Panel 147's R4 adopts one, marked on the acquiring CALL, and it has its own milestone |
| An INFERRED release obligation — the compiler deduces that a call hands a handle over because the binding elsewhere declares a releaser for that type, so no mark is written on the acquiring call | **refused because twelve of nineteen real headers make it wrong, and the wrongness it produces is a compelled free** (panel 148, 2026-09-14, M-marked-acquisition; ratified 2026-09-14). **The count is the refusal and it was taken from headers rather than argued**: in twelve of nineteen libraries surveyed, the same library declares BOTH a releaser for a type AND a function handing back a *borrowed* instance of that same type, so an inference keyed on *this type has a releaser* marks the borrowed one too. `SSL_get0_peer_certificate` and `SSL_get1_peer_certificate` are **adjacent lines** in `openssl/ssl.h`, differ by one digit in their names, return the identical C type, and are opposite in ownership — and a probe taking both through one function type compiles with **zero warnings under `-Weverything`**, so clang cannot separate them either. The ffi seat then stopped arguing and reproduced the corruption **twice** against real libraries. **What makes this a refusal and not a price** is the direction of the error: an inference that is wrong does not omit a release, it COMPELS one the program does not own, which is §1.12's corruption rather than §1.12's leak, and CLAUDE.md § Precedence rank 3 settles it. **The falsifier, and it is the ffi seat's own words**: a rule, derivable from header text alone, separating `SSL_get0_peer_certificate` from `SSL_get1_peer_certificate`, with a measured false-acquire rate of **zero** across the twelve. Produce one and this row becomes a cost argument. **What this row does NOT refuse**: the obligation itself. It is written rather than inferred, and `acquires <releaser>` names the function that ends the life — panel 148's R2, in the language since 2026-09-14 |
| A mark (`acquires`, `borrows`, `consumes`) on a `ptr`, or on any result or parameter whose type reaches no handle | **refused because the word cannot be read there, and a word nobody reads is a comment that looks like a guarantee** (panel 150 R3, ratified 2026-09-15; `error[unread_mark]`). `check/acquiring.hero` keys its map on the handle's DECLARATION and a `ptr` has none, so `malloc(size: u64) -> ptr acquires sqlite3_notafunction` checked at exit 0 and the pointer leaked at exit 0 with zero diagnostics on every platform — the silent half of defect 037. Obeying the word was measured to be worse than ignoring it: `fopen(…) -> ptr acquires free`, released with `free`, is *attempting free on address which was not malloc()-ed* under the sanitizer, and the two `netdb.h` releasers swapped are a `SEGV` inside `freeaddrinfo`. Not widened to `ptr`, because the type system holds no pointee for one and the rule that reads the mark has nothing to key on. **What a program does instead**: name the C type the pointer stands for — `record Block tag void` is `void *`, `record AI tag addrinfo` is `struct addrinfo *` since the same day — and every mark on it is read. **The falsifier**: a program that is correct, needs the mark, and has no handle spelling. `one_tag_one_type` caps `tag void` at one per program, so two opaque `void *` families bound in one program — `malloc`/`free` beside `dlopen`/`dlclose`, say — is that program: the second family is a `ptr` with no mark, which is what it was in effect before this row. The day such a program is written and needed, this row is wrong and the row above it about the tag is where the answer would go |
| Line coverage (`heroes cover`, a per-line executed/not-executed report) | **refused because on a §1.11 program the number measures the glue and reports it as the program** — the first row here whose subject is a tool rather than a language form, which is why the column head above says *or tool* (panel 144, 2026-09-13; M-deferral-ledger's last item, where the answer was owed because the word `coverage` occurs **once** in this document, at :132, meaning *spec* coverage, and **zero** times in `spec/heroes-spec.md`, so a production reader finds a silence rather than a ruling). Instrumented rather than argued: a real SQLite binding compiled with `clang -fprofile-instr-generate -fcoverage-mapping` and linked against real `-lsqlite3` executed eight SQLite entry points, prepared and stepped a 65 KB statement and bound 65 532 values — and **`sqlite3` appears 0 times in the `llvm-cov` report**, while **all 8 `hero_ffi_probe_*` functions read 0.00%**, they being emitted so clang type-checks an argument list and never called. So the instrument reports 0% on the lines that do the checking and nothing at all about the library that, by §1.11, **is** the program. `heroes mutate` is the instrument this language already has and it reaches where coverage cannot: over the two pure bindings, 79 mutants, 66 killed, **not one survivor at a C call site**, **44 of 44** one-character edits to `extern` names dead at compile time, and the two constructs mutation cannot reach — the `cstr` lend and the `owned` freer — are compile errors by construction. **Two falsifiers, the first stronger**: an instrument that attributes executed regions to the C library a Heroes program calls, without that program building the library from source — name one and this becomes a cost argument rather than an honesty one; **or** a defect class `mutate` cannot reach because no operator produces it **which a covered-line report would have named** — a line no test runs carrying a defect no operator kills. The second was the ledger's own and **half-fired** at this sitting: `compiler/mutate/edits.hero:322-323` returns `""` for every arithmetic and relational operator, so `i < n` → `i <= n` is unreachable by mutation, but that defect sits on a line that ran in a test that passed, so coverage is blind to it too. It argues for a sixteenth operator, not for a tool. Either falsifier's home is `docs/measurements/`. **This refuses the per-line report and nothing else**: §132's spec coverage and M-corpus-coverage, closed 2026-09-02, are two practices this project performs under that word |
| A code generator that reads this compiler's IR and writes anything but C (QBE's IL, LLVM's `.ll`, wasm, machine code) | **refused because the C clang checks against the headers is the C that runs, and a header's doors, macros and `inline` functions, the runtime's own `heroes_runtime.h` among them, are reached only by compiling C** (§1.11 points 2 and 3, spec § 13): a second generator would either transcribe what clang read, so that what runs is not what was checked, or compile a C unit beside itself for every crossing, which is this route with a second one to keep in step. QBE by the author's word of 2026-12-03, *never*, given when asked whether it meant *not now*; `.ll` and wasm from the IR by panel 265 in its own name. **What would make it wrong**: a robustness class (§1.12), or a program the compiler needs, that the emitted C cannot close or express, with the C-level remedies tried named in `docs/measurements/`, and that a code generator from the IR can; its witness is a program in `tests/golden/` that aborts wrongly, corrupts memory or cannot be built on the C route. The nearest candidates on the row's day, neither a witness, are a frame sized by a whole function's body (feature 813; panel 107's row, scored 2026-12-03, 2 of the compiler's 13,908 functions over 65,536 bytes of frame at `-O0`), and the guaranteed tail call, which C as clang reads it expresses (`musttail`, 100,000,000 calls at `-O0`). **A bound on the reason, not a falsifier**: a route that keeps clang reading every header and generates the code otherwise, every binding refused today still refused, makes this row a cost argument rather than a robustness one. **And a question it leaves to another row**: whether a program crosses to a machine its compiler does not run on is M-microcontroller-verdict's (decision 820 refused cross-compilation, 2026-09-03); if a crossing is admitted, a target no C compiler generates code for and another generator does is a second falsifier, and this row is read again. **This refuses a second code generator from the IR and nothing else**: not a C compiler below the emitter, whatever it is built on (clang, `zig cc`, GCC, TinyCC, cproc on QBE), which is §3.2's question and M-microcontroller-verdict's (and was M-standalone-compiler's until that row retired into none on 2026-12-08, the C toolchain staying the machine's: M-delivered-toolchain's decision 3, panel 270's R7), spec § 13 holding each to clang's reading of the header or to a spec change paid under §1.6; not a second emission of C from the IR for another C compiler, owed an instrument that its boundary's lines are the ones clang checked; not a consumer of the IR that writes no code (`compiler/cli/`'s questions to clang, `compiler/ir/verify.hero`, an interpreter, which would need a Principle 0 ticket of its own); and not the emitted C compiled to wasm by a C compiler, M-online-compiler's question, which needs the runtime ported first (577 errors for `wasm32-wasi` on 2026-12-03) (panel 265, 2026-12-03; ratified by the author's readings of 2026-12-04 and 2026-12-06) |

**What the closures row rests on, since a refusal is held to a feature's standard** (§12 of
CLAUDE.md; panel 119, and every number below was run on 2026-09-08 rather than recalled).

**§1.7's subtraction is 21 declarations.** Part 7 item 1 promised to *"delete the handful of named
one-line helper functions that currently exist only to be passed around"*. Under that exact
wording — passed by name and never called — the whole tree holds **21 declarations and 66 lines,
every one of them in an example program**, in seven files, four of which are the programs whose
*subject* is the higher-order function. `compiler/` holds **none** counting every use, and one
counting production uses only. The compiler, 190 modules and 55,361 lines, passes a function as a
value at **4 production sites** — none of which captures anything — with 13 of its 17 value sites
being `test` doubles, and it calls `map`, `filter`, `fold`, `find`, `any` and `all` at **zero**
sites: it writes loops. `docs/measurements/020-four-sites-in-fifty-five-thousand-lines.md`.

**The reader-facing cost is the `@` cell, and it is unrefusable.** A `total: i64 @ 0` captured by
copy freezes at the moment of capture, and a later read yields the stale value. A *write* to a
captured cell is refusable by a checker; a *read* is not, because whether the frozen value was the
one wanted is undecidable, and §1.2 cannot price it — there is no error round trip. Every language
a model has read captures by **reference**, which makes the accumulating closure the textbook
idiom, so this language would compile it and print the wrong number. **Java 8's rule is the
precedented repair** — *"lambda expressions close over values, not variables"*, mutable capture
refused outright — and it costs spec tokens this language does not have: the only draft that states
what happens to a captured `@` cell is the **+118** one. That is what the sitting is named after.

**The falsifier does not rest on capture by copy being dangerous, and that is deliberate.** History
says the opposite: Go shipped a breaking change at **1.22** (2024-02-06) and C# moved the `foreach`
variable inside the loop at **5.0** (2012), both to repair capture by *reference*, and **no language
that shipped capture by copy has reversed it**. So the row's falsifier is compiler need or a
measured Part 11 effect, plus a representation — never an argument about copying.

**The C boundary is where the refusal stops being about price.** `hero_desc_func`
(`runtime/parts/desc.c`) declares **8 bytes**; a closure over one `i64` and one `str` is **32**.
Compiled against a real `sqlite3.h`: the cast at `sqlite3_busy_handler` passes clang at **exit 0
with zero diagnostics under all fourteen flags** and dies **exit 139** at run time; the array route
is a heap-buffer-overflow with 24 of 32 bytes silently truncated; `hero_copy_func` is a bare
assignment with `hero_drop_nothing`, so a captured `str` is use-after-free the moment its source
binding is released; and `hero_eq_func` reads 8 of 32, so **either field order answers EQUAL about a
case it should not**. Panel 013's 2026-08-04 condition — *"the type system will have to distinguish
capture-free at the boundary"* — is discharged and sharpened: the `_Static_assert` probe is
generated from the **declared type**, so it is not *distinguish at the boundary* but **distinguish
everywhere**, and `compiler/emit/callback_guard.hero`'s own falsifiable claim — *"it dies the day a
function value can be produced without a `func_ref`"* — is falsified by construction, because a
closure is constructed rather than address-taken.

**The capture-free narrowing is the form that returns**, and two things a future sitting need not
re-derive. It carries no veto, fits at **+57**, changes nothing at the boundary — an unnamed
capture-free function is still a function whose address `func_ref` takes — and is refused here only
by Principle 0: no measured Part 11 effect exists, and the seat that approved it measured that it
buys **nothing** on all three of its tasks. First: a generated name must come from **module plus
source-order index**, never from the type, because `compiler/emit/synth.hero`'s `content_key` is a
function of the type's rendering and two unnamed functions of one type would collide.
Second: **Zig accepted that exact proposal in 2020 and rejected it in 2023**
(`ziglang/zig#1717`, closed `not_planned`).

**And refusing is the mainstream position under this language's constraints, not an eccentric one.**
Four languages with manual memory, a C ABI and no hidden allocation refuse capture in writing —
Zig (`ziglang/zig#229`, 2020: *"too easy to accidentally close over a pointer to stack memory and
clobber your stack"*), Odin, C3, and **Oberon, since 1988 and never reversed**, whose report forbids
assigning a nested procedure to a procedure variable and which self-hosts. Only Hare leaves the door
open, and has for five years. Against that, **no study in any language measures how much code
closures deleted**: the literature counts sites converted and lambdas written, and the one
randomised trial on the ergonomic half found participants *"spent more time with compiler errors,
and have more errors, when using lambdas as compared to iterators"* (ICSE 2016). The 21 above is
the only measured number.

**Inline blocks (Kotlin-style, Part 7 item 12 until panel 119) are examined and deliberately
*unplaced* — they are neither on this list nor on Part 7's.** Not on this one, because the seat
that vetoed the drafted form then named a form it *would* approve, so a permanent refusal would
refuse something a judge said yes to. Not on Part 7's, because that preamble claims its items lose
*only* on simplicity, and this one also loses on **locality**: the meaning of an indented line would
depend on a signature that is not on the screen, and the spec's *"significant and rigid"* would stop
being true. It is also weaker than it looks — a block is expanded at one call site, so it cannot be
stored in a parameter, cannot cross a recursive call, and **removes not one parameter** from the
corpus's largest context-threading site, which is a recursive dispatcher; and it contributes **zero**
new C symbols, which is a null result in the good direction. **Three conditions return it,
jointly**: a **caller-side marker** that makes the construct local, in the spirit of `@` at the call
site · a ruling on `return`, `break` and `continue` crossing the block boundary, which item 12's own
text never asked and which Kotlin (legal, and needing `crossinline` to forbid), Ruby (legal, and a
`LocalJumpError` when orphaned) and Smalltalk (returns from the home method) answer three different
ways · and **the inlining pass priced** against `compiler/ir/mono.hero`'s 368 code lines, the
compiler seat having reported the pass as *unrun* rather than estimating it. No such pass exists
today: all 18 hits for `inlin` in `compiler/` are the word in other senses.

**Compile-time evaluation (`comptime`, `constexpr`, CTFE) is examined and
deliberately *unplaced* — it is neither on this list nor on Part 7's** (panel 039,
2026-08-12; the long form is `docs/panel/039-comptime-and-part-6.md`, whose
§ Appended 2026-09-04 tables the seven capabilities the word bundles). This
paragraph exists so the word is greppable: an answer reachable only from a
session note is uncitable under CLAUDE.md §1, and that is exactly how the
question came to be asked twice — the note that held the table was retired on
2026-09-04 and the table moved into the sitting for this same reason. The row above does **not** cover it — three
judges found that reason false of comptime, and its author is the source: Zig has
comptime *so that* macros are unnecessary, which runs the implication the other
way. Nothing on the closure list (§1.0) needs it; the strongest case in a language
with no standard library is the header constant, and §4.19's `extern constant`
answers that by **computing nothing** — the preprocessor evaluates, `_Generic`
type-checks, an accessor returns. Neither list took it: Part 6 was refused because
a one-line rejection here is falsified by this compiler's own output (every
emitted unit asserts `__builtin_constant_p` twice, with no `extern` in the
program), and Part 7 was vetoed because its preamble claims its items lose *only*
on simplicity, which is false of a pass that would duplicate 1,754 lines of
runtime semantics and contradict the structural refusal, in `heroes/src/ir/mono.rs` of the Rust bootstrap at `m-bootstrap-archive`, of a depth
limit. **Three conditions return it to the table, jointly**: a measured Part 11
effect that `extern constant` does not already close · a *structural* termination
argument of `mono.rs:24-33`'s standard, never a quota (Rust shipped one and
removed it in 1.72; Zig's is bypassed by generic types into a compiler segfault) ·
and a named deletion, because §1.7's test is subtraction and generics passed it
where this does not.

---

## Part 7 — Deferred, in order

These lose only on the *simplicity* vertex, which means they are postponed rather than refused. The
distinction matters and depends on which vertex said no.

**Two items have left this list and their numbers are kept struck rather than reused** (panel 119,
2026-09-08): item **1**, closures, to Part 6, and item **12**, inline blocks, to the *unplaced*
paragraph under Part 6's table. Both left because the preamble above stopped being true of them —
closures lose on more than simplicity, and inline blocks lose on locality, which is a veto rather
than a price. A number is never reused, because Part 7's numbers are cited across the record.

**Nothing on this list is considered until the Principle 0 closure list (§1.0) compiles itself.**
The ordering below is not negotiable before the fixpoint; items 2–4 are the exception because they
are *on* the closure list.

1. ~~**Closures** — v1.5, immediately after the first running program. Much cheaper than usual
   thanks to value semantics (capture by copy = a record plus a function pointer). Will delete the
   handful of named one-line helper functions that currently exist only to be passed around.~~
   **Left this list for Part 6 at panel 119, 2026-09-08**: refused on cost alone, with its falsifier
   in the row and the measurements under Part 6's table. The number stays 1 because Part 7's numbers
   are cited. Every claim in the struck text was measured false that day — the handful is 21
   declarations and all of them are in example programs, the cost is 282 match arms in 74 of 190
   modules and +118 spec tokens against 70 free, and *"capture by copy = a record plus a function
   pointer"* is the sentence the C boundary refuses, because `hero_desc_func` declares 8 bytes and
   that record is 32. The **capture-free** narrowing is named in Part 6 as the form that returns.
2. **File I/O** — `read_file(path) -> str?`, `write_file(path, s) -> ()?`. Two functions via FFI to
   `fopen`/`fread`. **Required for self-hosting.**
   **ENTERED 2026-08-12, and this line never said so** (author decision at panel 036,
   https://github.com/heroes-lang/heroes/issues/239; landed
   at M-ffi-ladder step 2, `6a58d47c`). Both names are in spec § 11 today, with `exit(code)` beside
   them, and the route is the half the sitting decided against this item's own text: **not** two
   functions via the FFI, because file I/O through the FFI as specified is impossible rather than
   awkward — no buffer type, no allocation, no `cstr`→`str` — and **not** compiler built-ins, because
   the compiler-engineer vetoed on §1.7, a `T?` being a per-translation-unit generated struct the C
   runtime cannot name. They are Tier 2 over `hero_os.h`: the spec carries the four names and
   signatures, and where the code lives is not something a reader can observe. **Noted 2026-09-17**,
   at the site refresh that put the deferral list in front of a reader and found this item and the
   next reading as deferred for thirteen months of work that had shipped. **Amended 2026-10-27 by
   the author's decision 2228** (panel 230's R6, https://github.com/heroes-lang/heroes/issues/2228):
   a program may bind `hero_os.h` itself, as 10 programs of `examples/`, 31 of `tests/` outside the
   recovery corpus and 12 files of `compiler/` do, and that is the language's door, not an
   accident: spec § 13 names it for threads, processes and files, and its functions' stability is
   promised with the rest at M-compatibility-promise. A built-in writing a line on stderr, which
   the sitting made wait on this answer, therefore stays waiting on Principle 0.
3. **Command-line arguments** — `args() -> [str]`. One function. **Required for self-hosting.**
   **ENTERED 2026-08-12, same decision, same route** (panel 036). `args() -> [str]` and
   `args_checked() -> [str?]` are both in spec § 11, the second added 2026-08-24 (`1998b6f5`) when an
   argument that is not UTF-8 stopped killing the program: `args` aborts on one and `args_checked`
   hands back the failure. **Noted 2026-09-17.**
4. **Modules** — ~~`use "list"`~~ **landed at panel 031 as `use list`**, a bare identifier rather
   than a quoted path: one file per module, always-qualified references (`list.map`), no
   `import *`; since M-package-layout (2026-09-02, panel 099) a `use` may be a path, `use net/http`
   binding `http`, and `as` renames a binding (`use syntax/decl as sd`) (corrected 2026-11-06,
   panel 234's R11). Qualification costs tokens but **buys locality**:
   seeing `list.map` tells you where it came from without searching. **Required for self-hosting** —
   a compiler is 5–8k lines and one file is masochism. Cut from v1 because self-hosting is not the
   v1 goal; this returned ~60 spec tokens that paid for other additions, and the return cost **+71
   measured** to discharge — 11 over, on the legal example and the transitivity rule that two judges'
   evidence bought. The spelling changed because Go's quoted path is the one form with a documented,
   frozen defect (a file's imports cannot be resolved syntactically) while Nim's identifier rule
   leaves adding strings additive.
5. **`alias`** — `Env = alias` / `{str: i64}`. Deferred on the strongest possible ground:
   **reversibility.** It is the only purely additive thing in the language — adding it in v2
   invalidates no existing code, changes no rule, touches no core. Precedent: Go shipped in 2012 and
   added transparent type aliases in 1.9, in 2017. Five years, nobody died. When added, make it
   **transparent** (not a new type, fully interchangeable) and make **errors expand the alias**
   (`expects: Env = {str: i64}`), which restores the locality the indirection costs. Call it `alias`,
   not `type`: `type` suggests you are creating a type (misread, same family as
   `enumeration`/`variant`), and `type` is far too common an identifier to burn. Keeping `type` free
   also leaves the door open for v2 **distinct types** (`UserId` and `PostId` both ints but not
   interchangeable), which catch a real class of error but cost conversion syntax.

   **DEFERRED AGAIN, dated 2026-09-13, with a return condition — and the paragraph above is
   corrected underneath rather than over** (panel 135, M-deferral-ledger step 1, five seats, no
   veto; `docs/panel/135-the-form-was-cheap-and-the-reasons-under-it-were-borrowed.md`).
   Principle 0's burden is unmet on both branches: the compiler compiles itself with no alias,
   and no Part 11 effect is measured or measurable today — metric 3 is blind to a transparent
   alias by construction (same type, same kill rate) and metrics 2 and 4 have no instrument.
   *"Neither, and it waits, regardless of elegance"* (§1.0). The token case was measured rather
   than argued: the strongest one in the tree is `examples/interpreter/run/expr.hero`, where a
   12-token function type is spelled six times and one alias saves **48 tokens, 1.4%** of the
   file; in `compiler/` the most repeated function type, `(function(A) -> B)` at 9, is generic
   and cannot be aliased at all, and the most repeated spelling of any kind, `{i64: bool}` at
   77, is six tokens long and at most 8 in one file. The compiler seat priced it without a
   prototype (a change to `compiler/` is testable only through the twenty-minute rebuild a
   sitting forbids), so its figures are counted estimates by analogy: **~140–180 code lines** on
   the one route it would accept — the alias erased where a written type becomes an id,
   `compiler/check/lower.hero`, because `compiler/check/table.hero:5-9` interns every distinct
   type once and two ids are equal or they are not — with a new iterative cycle walk of about
   80 beside `compiler/resolve/cycles.hero`, 130 `DeclKind` arms in 52 files and 31 `TypeRef`
   arms in 15 files edited, and its owed half landing on `compiler/print/fmt.hero` (room 3 of
   1150), `compiler/ast.hero` (room 5 of 505) and `compiler/check/walk.hero` (room 11 of 1870).
   It deletes nothing (§1.7), and it retires in silence the parser's refusal of `T??` that
   `compiler/check/table.hero:66-67` relies on, unless the checker re-earns it.

   **CORRECTED 2026-09-16 (defect 051, panel 158's compiler-engineer and spec-warden
   independently, narrowed by its completeness critic).** The clause above cites those lines as a
   live invariant, and they were never one. The parser's refusal covers the WRITTEN form alone;
   the checker builds a nested fallible from a container's element type with nothing written
   passing through, measured three ways at exit 0 — the map read, the `find` route, and `wrap<T>`
   applied twice, the last naming `i64???` at 27 sites under `--dump-ir`. So the `alias` costing
   above does not rest on a refusal that could retire: the thing it names had already retired,
   silently, before this paragraph was written. The comment at those lines is corrected in the
   same commit, and the audit it owed was run: six consumers peel exactly one level without
   recursing, one level is the right depth for all six, and four of them were run on an `i64??`.
   **Nothing rested on the false half, which is a result and not an absence of one.**

   **Three of the paragraph's claims are false and are struck here, the number kept.** *"Go
   shipped in 2012 and added transparent type aliases in 1.9, in 2017. Five years, nobody
   died"*: the dates hold (go1 2012-03-28, go1.9 2017-08-24), but a general alias `=>` was
   merged for Go 1.8 and **reverted on 2016-11-04**, and 1.9's warrant was gradual code repair
   when moving a type between packages — not brevity, which is what this paragraph argues
   from. *"The only purely additive thing in the language"*: additive for programs, not for
   tools — Go's own design document lists ten tools the form touched, its checker printed the
   expansion in errors for six years, and the 2024 repair (`types.Alias`) broke
   controller-tools, mockery and govulncheck; a reserved word is not additive either, and
   `alias` is not reserved today (`compiler/keywords.hero`, no arm; zero identifier hits in
   `compiler/`, `examples/`, `tests/golden/`), so the milestone that lands it reserves the word
   in the same commit as the spec text. *"Call it `alias`, not `type`"* is kept, but as a
   deliberate departure and not a precedent: Pascal (ISO 7185 §6.4.1), Modula-2 (§6.3),
   Oberon-2 (App. A, *"Ta is declared to equal Tb in a type declaration of the form
   Ta = Tb"*), Go, Rust and Haskell all spell the synonym with the word that also declares new
   types. And the spelling `Env = alias` above is corrected to **`alias Env = {str: i64}`**,
   because spec § 4's first sentence, *every top-level line starts with its kind*, is a rule
   the form obeys rather than a habit.

   **What the sitting settled about the form, so the sitting that admits it need not
   re-derive it.** Transparent, *one type everywhere* — the word reaches the constructor and
   `::` too, so `alias P = Point` admits `P(x: 1, y: 2)` and `P::x`, or the spec beats the
   compiler. **An error writes both forms**, `Env = {str: i64}`, and the one shipped,
   default-on precedent is Swift's `'Stride' (aka 'Int')`; Go, Kotlin and TypeScript each paid
   in their trackers for choosing one form. **An alias never names itself, even through
   another**: `alias Tree = [Tree]` is a compile error and never a loop, and the seat that read
   only the specification found the text as drafted *"could equally refuse or loop"*, which is
   the one silence §1.12 cannot leave. A chain is legal and what an error writes after `=` has
   no alias left in it. No generics — `"alias" ident "=" Type NEWLINE` carries none, and § 9
   already says *on functions only*. Not a `Member` of an `extern` group: it carries no C name
   for clang to check, and the FFI seat compiled that it changes nothing at the boundary (one
   typedef for two externs today, the alias owing that C byte for byte if it resolves to its
   target's type id and never reaches `content_key`). Two canonical spellings of one type then
   exist, so §4.15's sentence and `compiler/print/types.hero:4-6` change with it, and
   `compiler/print/fmt.hero` is split or its ceiling raised before the arm is written. **The
   payable text costs +26 vendored net**: the sentence and the production merged at § 4 after
   *every top-level line starts with its kind*, paid by removing the kinds sentence the
   `Declaration` production already states (**−43**) and § 3's *No aliasing exists anywhere*
   (**−6**), which is the one sentence a reader of `alias` will collide with; a draft's real
   count is unrun until a landing commit runs `--refresh`.

   **Return condition, falsifiable and naming instruments in this tree — any one of three.**
   (a) `heroes measure` on a non-generic type spelling reads **12 or more tokens** and `grep -c`
   finds it **10 or more times in one file** of `compiler/` or `examples/`, today's maximum
   being 6. (b) A commit in `compiler/` whose diff changes one structural type spelling at
   **8 or more sites** — Go's own warrant, scored by `git log -p`. (c) Part 7 item 10's sitting,
   panel 234, finds a header whose width vocabulary needs a name, which makes the form
   compiler-need rather than convenience — and that sitting, not this one, decides item 10.
   Registered as an observation that pays nothing under §1.6: when metric 2 first runs, a
   specification with `alias` beats one without by fewer than 1 task in 20 on first-try
   compile rate. **What the boundary actually asked for is the OTHER door this paragraph keeps
   open**: the seat that compiled the C found `sqlite3_step(db)` for `sqlite3_step(statement)`
   building at zero diagnostics and exiting 139, filed as defect 029, and a transparent alias
   catches none of it.
   **Run again 2026-10-25** (M-rechecked-issues): **(b) is met by the letter, twice.**
   `8cd394643` (defect 267) removes 8 lines spelling `{str: {str: bool}}` for the record
   `name_rows.NameSets`, and `44c500b40` (defect 530) respells `[Dead]` as `[flow_groups.Dead]` on
   10 lines, a type moved between modules; both were repaired by a record and a qualified name,
   with no alias. (a) reads 6 at most, as before. Issue 2209 takes item 5 to the item-10 sitting,
   panel 234, which rules whether (b) measures what it was meant to.
   **Ruled 2026-11-06** (panel 234's R10, ratified that day; issue 2209): **(b) does not measure
   what it was meant to, and is replaced.** It counts a refactor's size, while Go's warrant is
   gradual repair, a type moved between packages whose users cannot all be changed in the commit
   that moves it; inside one repository every user can be, so (b) was met twice with no demand. It
   becomes **(b') after `v1.0.0`, a type of a package this project publishes, Rebel's, moved to
   another package while programs outside this repository spell its old name**; (a) and (c) are kept, (c) not having fired at that
   sitting (item 10 below). Item 5 stays deferred and not refused, since (b') can come true; before
   `1.0.0` the one use that would warrant the form, an old spelling kept beside the new, is refused
   by CLAUDE.md § 2 (the spec-warden).
6. **Doctests** — ~~v2, once the `test` mechanism is proven.~~ **DEFERRED AGAIN, dated 2026-09-13,
   with a return condition** (panel 136, M-deferral-ledger step 2;
   `docs/panel/136-the-item-named-three-ancestors-and-the-two-it-needed-were-elsewhere.md`). **The
   stated condition is MET** — 641 `test` blocks in `compiler/`, 545 in `examples/`, the compiler's
   own tests one of the three suites — **and it triggered nothing**, which is the promise without a
   date this ledger exists to end, so the clock is struck and the reason replaced. What survives:
   §1.7's subtraction returns **zero**, the *"form budget"* the §4.18 paragraph cites exists nowhere
   in this repository, and the tree's **one** comment fence refutes the proposed wording twice over
   — it holds an `extern` group, which is a Declaration and not a Statement, so the form would stop
   the compiler compiling itself on the day it landed. **The form that returns is not the doctest**
   but the **documented test block**, Go's and D's shape, which obtains the same benefit with no
   second test mechanism and runs in the direction Part 6 already chose; `heroes doc` reads it
   (panel 253's R2). The four return conditions and what an ENTERS verdict would compel are under
   §4.18, beside the paragraph this line summarises.
7. **String interpolation** — **ENTERS**, ruled 2026-09-09 (`M-interpolation-verdict`; panel 121,
   ratified the same day; the spelling the author's): `f"line {n}: {word}"`, the brace active only
   behind an `f`, a hole admitting any expression with the scan stated, one AST node carrying the
   whole literal's span and desugared in lowering, `{{` writing one brace. Until that day this line
   said *deferred; `print` takes multiple arguments*, and three counts moved it: a bare-name hole
   would cover 56.9% of the holes real programs write (`docs/measurements/021`); the narrow rule
   costs MORE spec tokens than the wide one and refuses a `???` the spec promises is valid anywhere
   (`022`); and 211 literals in 39 of the compiler's own modules already hold a `{`, which is what
   gated the form behind a letter. The implementation is `M-interpolated-strings`, and it inherits
   panel 121 R5: `compiler/grammar_expr.hero` is a knot at its decided ceiling, a helper module that
   calls `parse_expr` closes a `use` cycle, so the hook that reads the holes stays in the knot and
   the ceiling rises by its lines with the reason written (CLAUDE.md §11's knot clause).
8. ~~**Traits / interfaces** — genuinely useful, but instance resolution is expensive. Their absence
   means there is no user-extensible iteration protocol: `for x in ...` stays a compiler special case
   for arrays, maps and ranges.~~ **Left this list for Part 6 at panel 137, 2026-09-13**
   (M-deferral-ledger step 3; `docs/panel/137-the-hole-was-two-operations-wide-and-the-answer-was-a-library-function.md`),
   refused with its falsifier in the row and the measurements under Part 6's table. The number stays
   8 because Part 7's numbers are cited. **Both clauses of the struck text were measured false that
   day.** *"Instance resolution is expensive"* merges three costs that are not one: coherence at
   compile time is Rust's recursive instances and Haskell's `UndecidableInstances`, monomorphisation
   codegen this language **already pays**, and dynamic dispatch it structurally cannot have, having no
   subtyping — while Swift's famous compile-time collapse is its constraint solver over overload sets
   and literal protocols, none of which exist here. *"Their absence means there is no user-extensible
   iteration protocol"* is **falsified six times**: C++ range-for looks for `begin`/`end` by name,
   Python duck-types `__iter__`, Go shipped `range` over a plain function in 1.23 having declined the
   interface proposal on its own table, Lua uses a metamethod, Nim rewrites `for` to a named `items`
   call resolved by ordinary overload lookup, and Zig refuses both independently — which is the
   conflation. **And the arithmetic was wrong**: `for` is a compiler special case for **arrays alone**,
   `range` being a library function returning `[i64]` and a map being `not_iterable`, so the item
   overstated its own cost by two thirds. The iteration half is **Part 8 wart 11's**, rewritten there
   with its true cause and its return condition.
9. ~~**Variant constructors as values** — the parser's `term` and `expression` functions are identical
   except for two names, and would unify into
   `sequence(@p, is_times, .product)` if a variant constructor could be passed as a value. This is
   the first place the language is measurably poorer than needed. Note it, don't fix it yet.~~
   **Left this list for Part 6 at panel 138, 2026-09-13** (M-deferral-ledger step 4;
   `docs/panel/138-the-item-named-a-parser-that-never-existed-and-the-route-was-already-in-the-grammar.md`),
   refused with its falsifier in the row. The number stays 9 because Part 7's numbers are cited.
   **Every testable clause above is false, and each was measured that day.** *"The parser's `term`
   and `expression` functions"* names no parser in this repository: the compiler's expression parser
   has been precedence climbing, one `binary(@c, @a, text, min_power)`, since **2026-08-04 at 04:10**
   — the commit that first built it, the day this item was written — and `git log -S` over all
   history finds the pair only in `examples/`. It lives in **one example program written twice**,
   `examples/calculator/parse.hero:84-107` and `whole.hero:238-261`; `examples/spreadsheet/formula.hero`
   is not a third instance, since its pair returns `f64?` and builds no variant. *"Identical except
   for two names"* is **three** by one seat's count and **four** by another's, `term` appearing on
   both sides. *"Would unify into `sequence(@p, is_times, .product)`"* **would not compile even with
   the feature granted in full**, because a function type cannot carry `@` at all
   (`error[expected_type]: expected a type, found `@``; `compiler/ast.hero:319-330` has no inout
   flag), so the sub-parser is not passable and the spelling is one parameter short. And
   *"measurably poorer"* is unearned: no language designer has published a measurement of what
   first-class constructors saved, and the only measurement in existence is this sitting's — **two
   lines per constructor against a corpus of zero**.

   **What the corpus actually wanted, compiled rather than argued**: dispatch the constructor with
   an exhaustive `match` on the value already in hand — `function joined(sep: Tok, children: [Expr])`
   returning `match sep` — which deletes both wrappers, needs no feature, and is **strictly safer**,
   because adding a case to the variant makes the dispatch `error[non_exhaustive]`, a compile error
   a function value would not have caught. **And the form that returns is a spelling already in the
   grammar**: `Expr::product` on the `::` operator, which since panel 132 already means a member
   named on its declaring type and checked against the declaration. It closes every silence the
   proposed spelling left open — `.plus` keeps the one meaning §4.5 gives it, the variant is named
   so nothing depends on the expected type, and `xs.map(Expr::number)` is decidable where
   `xs.map(.number)` is not. It is not free: `Expr::sum` is `error[variant_in_value_position]`
   today, and panel 132's own landed price for a new member node was +388/−95 across 28 files. It is
   recorded and not adopted, because no seat measured it and a sitting does not escape a measured
   refusal into an unmeasured route.

   **Corrected 2026-11-15** (batch 39, read by lane b39-examples): the pair stands at
   `examples/calculator/whole.hero:286` (`term`) and `:299` (`expression`) since batch 38's
   repair of defect 2548 moved the whole form's lines; `parse.hero:84-107` still holds it
   (`grep -n '^function term\|^function expression' examples/calculator/*.hero`). The citation
   above was true when it was written.
10. **Sized integers** (`i8 u8 i32 u64`) — the highest-risk addition in the language, because
    conversion rules are the most expensive spec item that exists and the number-one error source
    in C. Design with care, never in v1. **The reason was mis-filed and is corrected here**
    (panel 041, 2026-08-12): this row read *"needed for any binary format"*, which is a v2 case,
    when the live pressure is the **FFI** — §1.11's founding constraint, inside v1. Same shape as
    the `Macros` row panel 039 repaired: a correct decision under a reason that does not describe
    the real case. **The program that would make this row wrong is `strlen`**, not `SIZE_MAX`:
    `extern function strlen(s: cstr) -> i64` is `ffi_return_type` and no result type exists to
    correct it to, whereas `SIZE_MAX` is unreadable under *every* option on panel 041's menu — a
    `u64` that can only be converted aborts, so naming it as the falsifier would name a case no
    addition closes. What §4.19 actually asked for is a **C-width** vocabulary (`c_int`, `const`),
    which is this row; a Heroes-width `u64` wearing a C-width name is not.

    **The named falsifier has since been produced, and the row survives on its last sentence
    rather than on it** (panel 052, 2026-08-14). `extern function strlen(s: cstr) -> u64` now
    compiles and prints `5`: panel 042's eight widths gave the result type this row said did not
    exist, so *"no result type exists to correct it to"* is no longer true and must not go on
    being read as the reason. What still holds is the distinction the row closes with, and panel
    052 measured it from the other side: the repair table of `heroes/src/emit/ffi.rs`, in the Rust bootstrap at `m-bootstrap-archive`, can propose `i32` for a C
    `int` and **cannot propose anything for a C `long`**, which is 64 bits on Darwin and Linux
    and 32 on Windows. A Heroes width is a number; a C width is a question about the machine.
    **The new falsifier, stated so it can expire in its turn**: a program the closure list or
    §4.19's ladder needs, binding a C `long`, `size_t` or `unsigned long` **parameter**, whose
    correct spelling is the same on all three CI legs. Produce one and this row is wrong. Until
    then the check does the work the vocabulary would have: `ffi_parameter_type` refuses the
    binding rather than letting a width be guessed.
    **Corrected 2026-10-25** (M-rechecked-issues, run on this Mac only): the check refuses a wider
    or other-signed parameter, and a narrower one builds, C converting it exactly (spec § 13):
    `labs(x: i32)` against `long labs(long)` builds and prints 5, `labs(x: u64)` is
    `ffi_parameter_type`. So `i32` is a spelling of a C `long` parameter that builds here, unrun on
    Linux and Windows, and no program the closure list needs binds one.
    **Corrected 2026-11-06** (panel 234's R10, ratified that day, on the ffi-pragmatist's twelve
    binding probes, run on this Mac and on Linux arm64, Windows unrun): the falsifier above names a
    **parameter**, and a parameter has a spelling every leg shares, a narrower width C converts
    exactly: `i32` for a C `long` on all four CI legs, at half its range on three of them, and `u64`
    for `size_t`, 64-bit on all four by the record. What has no shared spelling is a **field**,
    whose layout must match its header's, since a C `long` is four bytes on Windows and eight on the
    other legs. **The falsifier is therefore**: a program the closure list or §4.19's ladder needs
    that declares a C `long` or `unsigned long` **field** in a `.hero` file and must build on all
    four CI legs. Produce one and this row is wrong. Such a field a package meets, `struct timespec`'s `tv_nsec`
    first, stays in the platform layer's C (panel 234's R6), which hands the clock across as
    `int64_t` nanoseconds.
    **Corrected 2026-11-10** (panel 243's R1, ratified 2026-11-11, defect
    2421; the spec-warden's wording widened to the sitting's whole scope): a parameter's shared
    spelling holds through a prototype, and past a header's `...` there is none. C converts nothing
    there and `va_arg` reads the type the callee asks for, so a C `long` read there has no spelling
    every leg shares: `i32` reads wrong on three legs (`-1` printed `4294967295` on this Mac), and
    `i64` is `long` only on Linux, `long long` on this Mac, the same width and by C11 §7.16.1.1p2
    another type, and four bytes wider than `long` on Windows; and a `cstr` read by `%d` prints its
    pointer's bits (`n = 42259872` at exit 0, the sitting's critic). Every argument passed by value
    past `...` is therefore refused, a number, a `bool`, a float, a record, a `cstr` or a pointer,
    and crosses through a header of the program's own: a `static inline` function of a new name
    whose prototype fixes the shape and calls the variadic through its own, a `long` there bound
    with `i32` as above, the literal format inside it where the callee is a format function, and
    `-Wformat-nonliteral` kept an error in every group header's region, as `-Wformat` is, so a door
    forwarding its format with data arguments is refused; never a re-declaration of the variadic
    (panel 052). **Corrected the same day** (panel 245's critic, its first pass): the flag fires only
    where data arguments follow the format, so a door forwarding a format with none, `say(f) {
    return printf(f); }`, builds at exit 0 and reads what its format names (`%s` dies at exit 134,
    `%n` of SIGABRT), `-Wformat-security` being ignored in the region since defect 2036; the class
    is defect 2465's, before panel 245.
    **Corrected 2026-11-11** (panel 245's R2, ratified 2026-11-12,
    https://github.com/heroes-lang/heroes/issues/2475; defects 2465 and 2470): `-Wformat-security`
    is kept an error with `-Wformat` in the region (its S), so that door is refused at its line,
    its fix a literal format, `printf("%s", f)`; the one tracked program it refuses, defect 2036's
    correct `printf(m)`, is pinned as a known cost beside its fix. And **a function its header
    declares variadic is bound only through a door** (its D): a binding naming one with nothing
    past its `...` is refused at the binding, `ffi_call_shape`, since what the callee reads there
    is decided by a value only the run gives, `open` given `O_CREAT` creating its file `-rw-------`
    from the `va_list` and `sqlite3_mprintf` handed `n=%ld` printing `n=6160212704`, each at exit 0
    at batch 31's base (9febdd6c3), a correct `open(p, O_RDONLY)` refused with them, its door one
    line of C. The refusals past `...` cite spec § 13 only for what § 13 holds, and C11 6.5.2.2p7
    and 7.16.1.1p2 for what C does there (defect 2470's five sentences, and a sixth in
    `emit/ffi_mutable.hero`). The specification gains no sentence: the sitting's W0 waits on its
    payment and on the author, and the conservative alternative, S alone with C's contract stated
    here, is the sitting's record.
    **Corrected 2026-12-24** (panel 278, ratified 2026-12-25, defect 3344; everything here run that day on
    macOS arm64, Linux arm64 and Windows x86-64 by one compiler, `sources 405ccdaa77590617`): *a
    parameter has a spelling every leg shares* holds of a parameter passed **by value** and of no
    other. What an `@` parameter points at, the elements of a counted array, a field, a callback's
    parameter and a callback's result are held to the header's own width and sign, so at each of the
    five C's `unsigned long` is `u64` on macOS and Linux and `u32` on Windows (a callback's `long`
    result `i64` and `i32`), the other refused on each. Where one spelling serves, it is chosen by
    the values and not by the width: a parameter by value takes a type whose values each leg's C
    type holds, a result or a constant one that holds each leg's, so `i32` and `i64` for `long`,
    `u32` and `u64` for `unsigned long`, `u16` and `i64` for `wchar_t`. **And the class is not
    `long`'s alone**: it is every C type whose width or sign the platform decides, `uint_fast32_t`
    being 32 bits on macOS and Windows and 64 on glibc, `wchar_t` signed on macOS, unsigned on Linux
    arm64 and 16 bits on Windows. At the five a `static inline` function in a header of the
    program's own, its prototype at a fixed width, converts: one such header and one program crossed
    all five on the three, unchanged. **The falsifier is therefore**: a program the closure list or
    §4.19's ladder needs that meets such a type at one of the five and cannot cross through such a
    header. Produce one and this row is wrong. zlib's `uncompress` is not one: the sitting's
    ffi-pragmatist bound it through a header of its own, on macOS and Linux.
11. ~~**A `raw` module for low-level access** — see Part 9.~~ **Left this list for Part 6 at panel 140,
    2026-09-13** (M-deferral-ledger step 5;
    `docs/panel/140-the-document-had-already-ruled-against-part-9-and-nobody-told-part-9.md`), refused
    with its falsifier in the row. The number stays 11 because Part 7's numbers are cited. **This
    document had already ruled against Part 9's premise, in this document, and Part 9 was never
    told**: §4.10 above says *"§4.19's `ptr`/`cstr` sits outside the guarantee"* while Part 9 says
    *"everything that breaks the guarantees goes in `raw`: pointers"*, and §1.11 decided which one
    won — a language whose founding constraint is that everything a program reaches of the platform
    comes from C cannot put pointers behind an import. Both of the item's stated preconditions **landed on 2026-08-12** and woke
    nobody. And the escapes it would bound are **eleven, in two files**, against **56** extern
    declarations mentioning `ptr` across 37. The correction to Part 9 itself is beneath that Part.
12. ~~**Inline blocks (Kotlin-style)** — `repeat 3` / `with file("x")` where the last parameter is a
    block expanded at the call site rather than becoming a closure. This is the acceptable
    substitute for Ruby DSLs, because the function name is *written on the line* so you know where
    to look, the receiver is not implicit, and no dynamic dispatch is needed since the body is
    copied at compile time. Requires an inlining pass in the lowering; likely lands together with
    closures.~~ **Left this list at panel 119, 2026-09-08, and did not go to Part 6 either: it is
    examined and deliberately *unplaced*, in the paragraph under Part 6's table**, with three joint
    return conditions. The number stays 12 because Part 7's numbers are cited. Neither list fits,
    and the struck text is why one of them does not: it says the body is copied at compile time and
    never asks what `return` inside it means, which is the first question three languages answer
    three different ways. *"Likely lands together with closures"* is also now moot in both
    directions.
13. **Concurrency** — the largest gap. But value semantics puts you in the best possible position:
    **no aliasing means no data race is expressible IN A PROGRAM'S OWN VALUES**, since the program
    shares no state it would have to protect.

    **Those last five words were not here until 2026-09-06, and they are the whole of what panel 111
    found** (R7, ratified). The sentence is true of the values and false of the machinery holding
    them up: two threads that alias no Heroes value whatsoever still meet on the **reference count**
    of anything they both hold, which is not a value the program can see and therefore not one it can
    be careful with. The sitting measured that rather than arguing it — a shared `str` across 32
    threads is `heap-use-after-free` or a double free in 9 ASan runs of 10, and without a sanitizer
    the count drifts to 6290-9785 where it should be 1. It is worth the correction because it is
    precisely the sentence a reader would reach for to conclude that a worker thread is safe.
    `spec:47`'s *"There are no mutable globals"* is the spec-side twin and **stays as written**: that
    one is true, and it is true about the program rather than about the runtime under it.

    **The refcount half is closed at M-isolated-threads step 3**, and this Part's own second
    invariant below is why it was one edit rather than a redesign. What is still open is named at the
    line that holds it, `runtime/parts/cow.c`: `if (refcount == 1)` is a test and then a mutate, and
    an atomic makes that read whole without making the pair single.

    This is Erlang's 1986 insight (immutability plus message passing for concurrent systems) and the
    reason actors are natural there. The road is open and wide; it is simply far away. The shape is
    written down now — **isolated per-thread heaps, copying at the boundaries** — so the eventual
    implementation is a mechanical exercise rather than a redesign, and because two of its
    consequences constrain code being written today.

    - **A heap**, here, is the region where runtime-sized data lives: `str`, `[T]`, `{K: V}` and the
      records reached through them — not scalars in registers or on the stack. *Separate* heaps means
      each thread allocates from and frees into a region no other thread touches, so there is no
      shared arena and therefore no lock on allocation.
    - **A message is any Heroes value.** No message type, no envelope, no serialisation format. This
      falls straight out of §4.10: a value holds no pointer to data it does not own and no shared
      reference, so it is already a self-contained thing. An `i64`, a `str`, a `[f64]`, a record, a
      map — all equally valid, all handled by one rule.
    - **The transport is a mailbox** — one queue per thread; the sender copies into the receiver's
      heap and appends to the tail, the receiver pops from the head when it is ready. Deliberately
      boring, and it *can* be boring precisely because what goes into it is isolated by construction:
      the question that dominates shared-memory designs — what if the sender mutates it in flight —
      does not exist here.
    - **Two copy regimes, and they are not a contradiction.** Within a thread, §4.10's rule: share
      physically, copy only on mutation of shared data. At a thread boundary, the copy is
      unconditional and real. The first exists to avoid waste, the second to guarantee isolation.
      Expect two distinct code paths and do not try to unify them.
    - **The cost rule**, so the model gets used where it works: a boundary copy costs the size of the
      value. It pays off when **the message is small relative to the work it triggers** — send a
      slice, get back a number — and it is a bad fit for shuttling large values back and forth to do
      little with them. Which is why the first and probably only rung Heroes needs is plain data
      parallelism.
    - **Threads, not green threads, not coroutines.** OS threads — few, real, OS-scheduled — give
      *parallelism*, splitting work across cores, and are the only kind Heroes will use. Green
      threads (language-scheduled workers multiplexed onto OS threads) and coroutines (the suspend/
      resume mechanism they are usually built from) give *concurrency*, thousands of interleaved
      logical tasks. Heroes wants the first and not the second. Coroutines are already refused
      permanently in Part 6; green threads stay *here* rather than joining them because the vertex
      that says no is **simplicity** — a scheduler to write and maintain — and by this Part's own
      preamble that makes a deferral, not a rejection. The operative rule is blunt either way: **do
      not build a scheduler.**
    - **The one industrial precedent does not do what this describes, and the exception is the
      instructive part.** Erlang copies message data between processes *except* refc binaries (over
      64 bytes) and literals, which sit in a shared area with a reference count and travel as a
      pointer. So the boundary copy is not an absolute even in the system that made isolation famous,
      and its escape hatch for large immutable payloads is precisely a **cross-heap refcount** —
      which is an atomic counter, i.e. the one thing this design gets to avoid. That is a trade to
      make consciously if the copies ever hurt, not to rediscover.

    **Net effect on v1: two rules, both already true, both now invariants.** Reach the allocator
    through a **single point** — today that is literally one `malloc` and one `free`, both inside the
    `str` primitives in `runtime/runtime.c` — and keep refcount operations behind a **narrow,
    never-inlined boundary**: `hero_str_incref`/`hero_str_decref` are calls into a separately
    compiled translation unit, so no inlining can smear refcount arithmetic across code that a
    thread-local counter would later have to change. M-value-aggregates's array and map allocation is the first test
    of the first rule. Everything else in this item costs v1 nothing.
14. ~~**Declaration visibility** — `private` on a top-level declaration, hiding it from every other
    module.~~ **Left this list for Part 6 at panel 141, 2026-09-13** (M-deferral-ledger step 6;
    `docs/panel/141-the-premise-expired-the-ancestry-was-for-another-form-and-the-count-cannot-decide.md`),
    refused with its falsifier in the row. The number stays 14 because Part 7's numbers are cited.
    **Three of the paragraph below are false and are struck here.** *"One whole-program translation
    unit gives visibility no linkage consequence"* was true when it was written on 2026-08-12 and
    **stopped being true on 2026-08-26**, when M-separate-compilation landed: the compiler emits
    **157** translation units, a prototype per definition, and a never-called helper now gets
    external linkage — though the benefit is already bought without a keyword, since reachability
    pruning leaves a neighbouring unit zero prototypes for it, and what `private` would add is
    `static`, which is performance and a stated non-goal. **The ancestry is for a different form than
    the one costed**: all six languages named below default to hidden and **not one of them marks
    hiding** — Modula-2 a separate export list in a separate file, Oberon and Nim an asterisk on the
    declaration, Zig `pub`, Erlang a module attribute, Go the initial capital in the name — so a
    `private` keyword on a default-visible language has **zero** ancestry in that set, its real
    ancestry being Kotlin and C's `static`. **And both reversal citations are wrong as cited**: Rust
    RFC 0001 is about struct FIELDS rather than declaration visibility across modules, and the claim
    survives only with RFC 0026, which removed `priv`. **The two directions are also priced as one**,
    and they are not: the compiler cost is the same because the gate inverts rather than grows, but
    default-private carries **~1181 declarations** to mark and a **two-stage seed bootstrap**, the
    seed being a checked-in 796,427-line artifact that must learn to parse `export` before it can be
    regenerated over a marked tree.

    **"Direction unresolved and left to a count" is CLOSED, by measuring that the count cannot decide
    it.** Three methods ran on 2026-09-13 and read **49.5%**, **50%** and **50%** private-able of
    1868 declarations; the 42% below was another method, on a pre-port tree a third the size, in
    another language, so it never was one instrument run twice. A ratio hovering at half is not a
    tie-breaker and a fourth year of waiting would produce a fourth number near half. What could
    decide it is named instead and is runnable today: the per-file marker economy on a real
    multi-module binding, measured at **14 `export` against 33 `private`** on
    `examples/ledger/db/sqlite.hero`, once its 26 extern members — whose visibility
    `extern_across_modules` already fixes — are set aside.

    **What returns is not a keyword.** The compiler already computes the set and already owns the
    word: `HERO_TU_LOCAL` expands to `static` per module and `reach_of` already walks reachability,
    so the item's one surviving benefit — §4.4's unused rule reaching the top level — is available as
    an error class with no keyword, no AST field and no change to what `use` binds: *a top-level
    declaration that no other module names and that nothing in its own file uses is a compile
    error*. It does not record intent, which is the one thing a written marker buys, and that trade
    is written down here for the sitting that takes it. Measured beside it: Go's route is
    unavailable, because of 1868 declarations the 275 beginning with a capital are exactly the
    records, constants and variants — the case bit is spent on kind. Costed and deferred at panel 033, where five judges produced no vote to adopt. It is
    cheap — ~80 non-test lines, **zero** in the IR, the ownership pass, the emitter and the mangler,
    because one whole-program translation unit gives visibility no linkage consequence — and the
    landing form is fixed at **+18 measured** (the bare licence alone; the "not written on fields or
    variant cases" clause is a prohibition, and Part 6 now carries both for free). It waits because
    Principle 0's burden is unmet: not on §1.0's closure list, no Part 11 effect, and its offered
    §1-argument — that `private` lets §4.4's unused rule reach the top level — is refuted by the
    compiler, which already compiles one whole program and already proves that shape in
    `unused_use` at zero tokens. **M-selfhost-probe is the instrument, not an exception to this Part's
    preamble**: the probe reports blockages, and a blockage would put visibility on the closure
    list, which is what excepts items 2–4. Absent that it waits like everything else here.
    **Direction unresolved and left to a count**: default-private has the whole ancestry (Modula-2 →
    Oberon, Nim, Go, Zig, Erlang; Rust RFC 0001 and Swift SE-0117 both reversed *towards* it, none
    away), and three judges measured against it — 256 `private` markers against 355 `export` over
    this compiler's own tree, and a binding module is public by construction, so `export` is 20/20
    lines on libm and 287/287 on SQLite for zero bytes of object code.
15. ~~**The QBE backend — scheduled, post-fixpoint.** Not "if and when": one backend proves nothing
    about the IR's claimed agnosticism, and QBE carries the register-allocation and instruction-
    selection lesson this project originally wanted (~500 lines from the same IR; see §3.2 for what
    QBE is). Later still: LLVM textual `.ll`, or wasm (which brings sandboxing and the browser, and
    the genuinely instructive relooper problem). Emitting C, QBE and `.ll` in parallel is also the
    best way to understand what they have in common.~~ **Left this list for Part 6 at panel 265,
    2026-12-03** (the author's *never*, given when asked whether taking M-qbe-backend out of the
    chain meant *not now*; `docs/panel/265-no-code-generator-but-the-c-emitter-reads-the-ir-refused-with-the-one-falsifier-the-c-route-can-show-and-the-claims-that-rested-on-a-second-backend-withdrawn.md`), refused with its falsifier in the row, `.ll` and wasm from the IR with it; ratified by
    the author's readings of 2026-12-04 and 2026-12-06. The number stays 15 because Part 7's numbers are cited. Its
    *~500 lines from the same IR* was an estimate of 2026-08: `compiler/emit/` was 47,404 lines in
    191 files, and `compiler/emit.hero` 435 more, on 2026-12-03.
16. **Symmetric variant syntax — v2** (panel 035's historian; author decision 2026-08-12, taken in
    `/decide` over the alternative). Today the language is **asymmetric**: `.case(field: value)`
    builds and `.case name` matches. ML, Haskell, OCaml and Rust all use one syntax for both, which
    is why none of them *can* leave construction unstated — the rule that describes matching
    describes building. Heroes can, and did: variant construction is one of the silences panel 035
    counted, and it is the only one whose cause is structural rather than an omission somebody could
    have noticed. The two ways to remove the *possibility* rather than this instance were an **EBNF
    appendix in Wirth's manner** — every form stated once, mechanically, so a silence is a missing
    production rather than a missing paragraph — and **restoring the symmetry in v2**. The second is
    chosen: an appendix is spec tokens spent on a grammar a reader would then have to reconcile with
    the prose, and this project's own precedent is that the prose plus a compiler diagnostic beats a
    second description (panel 035's mechanism). **What that costs until v2 is stated rather than
    hidden**: construction stays unspecified, so a program written from the spec alone cannot build a
    variant, and Part 11's first-try measurement should expect exactly that failure and attribute it
    here rather than to the writer.

    **Both halves of that paragraph are falsified, and the correction is written under it rather
    than over it (2026-09-12, panel 133).** The stated cost stopped being true on **2026-09-11**:
    `spec/heroes-spec.md` § 9 has read *"Record construction is a call with field names, always
    mandatory: `Point(x: 3, y: 4)`, and a variant's case `.num(v: 7)` or `.plus`"* since commit
    `bae146ec`, panel 126's re-shaping, and nobody noticed this paragraph had gone stale. Panel
    133's llm-ergonomist, given only the specification, wrote `.circle(r: 3)` correctly and cited
    that clause before it was allowed to see anything else.

    **REFUSED to Part 6 at panel 142, 2026-09-13** (M-deferral-ledger step 7;
    `docs/panel/142-there-is-no-asymmetry-to-restore-because-there-is-no-destructuring-anywhere.md`),
    and **"v2" is struck as a verdict this ledger cannot carry** — it is a promise with no date and
    no return condition, which is the shape the milestone exists to end. **What panel 133 left
    standing is false one level up: there is no asymmetry to restore, because nothing in this
    language destructures.** A record pattern is refused by name, compiled that day —
    `error[expected_pattern]: expected a pattern, found a name (`Point`)` — so **build by label, read
    by dot** holds for records exactly as for variants, and a symmetric variant pattern would be the
    **first destructuring form in the language**, owing `Point(x: a, y: b)` in patterns too or
    leaving a new asymmetry where variants destructure and records do not. **The proposal creates the
    thing it removes.** And the price of the symmetric spelling is a rule already here: `.circle(r: r)`
    asks to bind the field's own name, §4.5 forbids shadowing, and the collision compiles to
    `error[shadowed_binding]` — so either a reader invents a second name at every pattern and the
    same arm compiles or not depending on what the function above it binds, which is a non-local
    intermittent error, or patterns are exempted and an arm silently captures an outer name, which is
    a new silent class. **The four cited ancestors do not survive checking for named fields**:
    Haskell's omission means ⊥ when building and wildcard when matching, Rust's `E::V { x }` means a
    USE in an expression and a BINDING in a pattern, OCaml patterns may omit fields where expressions
    may not, and **ML has no named-field data constructors at all**. **The decisive precedent went the
    other way deliberately**: Swift's SE-0155 proposed labels required in patterns and the core team
    modified it on 2017-04-20 because *"requiring associated value labels would be unduly onerous"*,
    settling on labels mandatory at construction and omissible in patterns — this language's
    asymmetry, chosen by a committee holding the symmetric option. Symmetry is also a **cost**: +12
    for the most favourable draft, +67 for the honest one. **The falsifier**: a measured Part 11
    first-try rate at which readers get variant construction wrong above 15%, or a decision to admit
    destructuring anywhere else in the language. **What returns instead is a sentence, not a syntax**
    — the document states construction in one clause and matching in another and never states the
    contrast, and one clause at +35 would convert that silence into a rule at zero productions and
    zero migration. And the reasoning is falsified twice
    over: **the EBNF was refused as an appendix and has now landed inline**, which is a third route
    neither this item nor panel 035 listed. The historian found it by reading the reports this
    project claims descent from — Wirth shipped the grammar **twice** in both the Oberon and the
    Pascal reports, inline beside the prose and again collected, so *"the prose plus a compiler
    diagnostic beats a second description"* was a departure from him rather than an application of
    him. **What stands**: the asymmetry itself, and the choice to restore symmetry in v2. What the
    grammar buys instead is that the asymmetry is now *visible* — `CaseExpr` and `Case` are two
    productions where one would do in ML, and a reader sees it without being told.

---

## Part 8 — Known warts

Do not hide these. Each was noticed by writing real programs in the language, and each was left
visible rather than patched with a second form.

1. **The header is still heavier than a one-line body deserves.** Panel 018 shrank it —
   `function is_digit(c: u8) -> bool` lost `= …:` and reads like the call site — but a realistic
   file still has nine one-line predicates whose header outweighs the body. On a real function
   like `tokenize` the proportion is right; on a one-line predicate it is not. This remains the
   strongest argument for pulling closures forward — those helpers exist mostly to be passed
   around.
2. **`constant` costs three lines for one number.** For a map of weights the proportion is fine; for
   an integer it isn't. Accepted, because a second form for scalar constants would cost more than it
   saves.
3. **Inline `if` as an expression takes four lines.** There is no `then` keyword and no brace form,
   so a ternary is:
   ```
   state = if t.done
       "[x]"
   else
       "[ ]"
   ```
   This is the first price of dropping braces. `then` was proposed and rejected: a second form of
   `if` to save three lines per file.
4. **Function type parens.** `(function(A) -> B)` needs its parens because declarations don't have any.
   Second price of the same decision.
5. **Errors are codes plus strings, not types.** Weak, and now measured: `typo-code` catches
   **0 of 25** (§4.6). Mitigated by asserting on `e.code`, and better mitigated by writing the codes
   as `constant`s, which makes a typo an `unknown_name` error for nothing.
   **This stays a wart and is deliberately not a Part 7 item** (panel 034): Part 7 admits what loses
   *only* on simplicity, and typed errors lose on three vertices — §4.12's positive rule (generics on
   functions only, **not on types**), Part 7 item 8's traits for any conversion, and the budget.
   Filing them as deferred would turn a wart into a promise. The price, measured against real
   `sqlite3.h` rather than argued: an error carrying what a C library actually reports
   (`sqlite3_errmsg`, copied through `hero_str_from_bytes`) is **32 bytes and refcounted**, and
   `ptr?SqlErr` is **40** — identical to today; the 16-byte win needs a payload-free error, which
   cannot carry a message. `?` across two bindings stops being a struct copy and needs a
   hand-written converter per *(from, to)* pair; `m[k]`'s runtime-built failure has no declared type
   to be; and `record R { next: R? }` is unchanged either way. Swift shipped typed throws in 6.0,
   a decade in and with full generics, and SE-0413 itself says *"Resist the temptation to use typed
   throws"*.
   **STAYS A WART, dated 2026-09-13, panel 034's ruling of 2026-08-12 unchanged and its number
   refreshed** (panel 144, M-deferral-ledger step 9). The *"0 of 25"* above was measured against a
   17-programme corpus in `docs/measurements/004`. Re-run this sitting,
   `./heroes mutate examples --operator typo-code`: corpus **120 programs**, **59 mutants, 0 killed,
   0%**. **The rate survives exactly and the magnitude is 2.4× stale** — which is the failure panel
   143 named one sitting earlier, a wart wrong in the direction nobody checks, found here in an entry
   this same ledger item owns.
6. **The unrecoverable indentation case** (4.15). One accepted silent-error class.
7. **A single-child node needs a one-element array**, because arrays are the only indirection.
8. **String concatenation is O(n²)** under value semantics — ~~**and so is the `[str]` you build to
   hand `join`** (panel 037, measured: 1 000 000 pushes 806 s).~~ The remedy that works today is
   chunked accumulation, not a language change; §4.10 carries the numbers and the refused
   alternative. ~~Needs `join`/`Builder` for compiler-scale output.~~
   **STAYS A WART, dated 2026-09-13, and the cost is in the SPELLING rather than in the shape**
   (panel 144, M-deferral-ledger step 9,
   `docs/panel/144-the-cost-is-in-the-spelling-and-nobody-had-written-the-cheap-one.md`).
   **The first half is true and re-measured on a ladder**: `s @ s + "x"` reads 0.12 · 0.40 · 1.43 ·
   5.39 s user at 100k · 200k · 400k · 800k, ratios 3.3, 3.6, 3.8. **The second half is false as an
   unconditional claim and was never updated after the repair it describes**: the place store landed
   in **`e4a475cd`, 2026-08-24** (*"944.76 s to 188.51 s"*), and §4.10 has said so ever since while
   this entry went on quoting 806 s. What replaces it, medians of three runs, `/usr/bin/time -p`,
   `user` read: **`parts @ parts.push("x")` on a bare local, 1 000 000 in 0.02 s** ·
   **`w.parts @ w.parts.push("x")` through a field, 50 000 in 11.51 s** ·
   **`put(@w.parts, "x")`, the field lent to an `@` parameter, 1 000 000 in 0.02 s** · hoisting the
   field into a local and storing back once, 200 000 in 0.00 s. **Twenty times the work in five
   hundred times less time, between two spellings of one operation.** The mechanical witness is
   `--emit-c | grep -c hero_array_push_owned`: **1** lent, **1** hoisted, **0** in-field.
   `compiler/ir/place_store.hero:36-39` says why — *"the path is empty … a path step would put a
   container between the slot and the header, which is the exact corruption panel 037 measured"* —
   and `@w.parts` resolves the path **at the call**, leaving the place bare inside the callee. **This
   repository had already found the route and forgotten it**: https://github.com/heroes-lang/heroes/issues/716
   reached the compiler's own arena by changing the call shape to `push_expr(@exprs: [Expr], node)`,
   and `heroes check` went **191 s to 88 s**. The reachability count nobody had taken:
   `grep -rn quadratic compiler/` returns **6 hits, all comments** — `text_lines.hero:14`,
   `state.hero:84`, `resolve/state.hero:159`, `measure/bpe.hero:53`, `emit/writer.hero:35` and `:62`
   — six places where this compiler's authors hit the cliff and worked around it by hand. **The
   `Builder` promise is struck on the compiler-engineer's veto**: `join` shipped and is Tier 1
   (§1.11), the largest Heroes program accumulates through a 267-line `Writer` record of ordinary
   Heroes, and a builtin `Builder` is **core** by §1.7's own test — it cannot be erased in the
   frontend and lands in descriptors, ownership and the emitter forever, 500-800 lines across six
   modules to replace a record a user can write. §2 Principle 0: the compiler does not need it.
   **The return condition**: `ir_place_store` firing on `x.f @ x.f.push(v)` directly, or 100 000
   in-field pushes under 0.1 s user — either one and this half dies for good. **What conservative
   would have been**, recorded so it can be chosen: strike the array half outright, as the
   ffi-pragmatist asked on bare-local measurements; refused because 50 000 in-field pushes cost
   11.51 s and a struck sentence would be a false one.
9. **UFCS is the one deliberate duplication**: `f(x)` and `x.f()` both work. Kept for chains,
   acknowledged as the exception to "one way only".
10. **`?` combined with `@` copy-out** needed an explicit rule (copy-out always happens) because it
    was undefined. Watch for other interactions of this kind.
11. **No user-extensible iteration**, ~~since there are no traits.~~ **and the stated cause was false
    (corrected 2026-09-13, panel 137).** The wart stands: `for x in v` takes an array and nothing
    else. Its cause is not the absence of traits — five languages extend `for` by **a name and a
    shape** with no interface anywhere (C++'s `begin`/`end`, Python's `__iter__`, Go 1.23's `range`
    over a plain function, Lua's `__pairs`, Nim's `items` rewrite), and Zig refuses traits and an
    extensible `for` **independently**, which is what shows the two are separate choices. The cause is
    that **both spellings that would open it are refused by rules this language already has.** A
    structural rule — `for x in v` calling a module's `function next(@it: T) -> E?` — contradicts
    §4.8's *"UFCS does not apply when the first parameter is `@`"*, since the loop writes no `@` at
    all, and the compiler already refuses the neighbouring shape by name; it also **drops a `T?` on
    every exit**, against §4.4's answer-the-error rule. A nominal trait is refused in Part 6 above.
    **The arithmetic is also corrected**: this was called a special case for *"arrays, maps and
    ranges"*, and it is arrays alone — `range` is a library function returning `[i64]` and a map is
    `not_iterable`. **What would make this wart worth closing**, measured rather than argued: the tree
    contains **five or more** loops advancing a C handle until it stops, against **two** today
    (`examples/ledger/main.hero:150` and `examples/tally/main.hero:66`, enumerated across all ~~22~~
    files holding an `extern` — **corrected 2026-09-13, panel 144: no method reproduces 22.**
    `grep -rl --include='*.hero' extern examples/` counts **24**, `grep -rlE '^extern'` counts **21**,
    and wart 15 below says 24 in an entry written the same day. Two counts of one population,
    disagreeing inside one document, because neither carried the command that produced it — CL-017,
    in this milestone's own work). A binding whose primary shape is a cursor would move that number honestly;
    until one exists, the case is unrun rather than argued. Two shapes are already known not to fit
    and are named so a later sitting does not rediscover them: an iterator whose termination is an
    out-parameter (`curl_multi_perform` — *"a pump, not an iterator"*) and one with no handle at all
    (`getchar`).
12. **Every name passes through a mangler** (§3.1): a valid Heroes identifier can collide with a C
    keyword or a libc symbol, and without the mangler a correct program fails to compile for
    reasons invisible to its author — the exact error class this project exists to eliminate. The
    mangled names are what `lldb` shows for variables at an `-O0` build, the one that describes
    them (panel 197; see Part 2's reworded debugger non-goal).
13. **An emitter bug surfaces as a clang error**, not a Heroes error. Mitigated — `#line` points the
    message at `.hero` source and the `-Werror` set catches the UB-shaped cases — but not erased:
    when the emitter is wrong, the author reads C.
14. **Error accumulation is manual**: `@diags: [Diagnostic]` threaded through every pass of the
    self-hosted compiler (§1.0). Legal, uniform, and slightly noisy; the price of having neither
    globals nor closures in v1.
15. **`"C:\temp"` is silently a tab** (panel 008). Reserving the backslash makes `"\d+"` a loud
    error, but it cannot catch a path whose next letter happens to name a legal escape. Inherited by
    every language with C-style escapes; the remedy is raw string literals, which v1 does not have.

    **STAYS A WART, dated 2026-09-13, and the entry above understates it in three ways** (panel 143,
    M-deferral-ledger step 8;
    `docs/panel/143-one-wart-is-an-inconvenience-and-the-other-erases-the-evidence.md`). **One: two
    escapes are eaten, not one.** `"C:\temp\report.txt"` is 16 bytes, `C : \t e m p \r e p o r t
    . t x t`. **Two: the emitted C is not a witness.** It reads `HERO_STR_STATIC(…, "C:\temp\015eport.txt")`
    — the tab half is **textually identical to the Heroes source**, so `--emit-c` shows only the
    carriage return. **Three, and it is the cost nobody had named: the failure erases its own
    evidence.** `perror` writes `C:` TAB `emp` **CR** `eport.txt: No such file or directory`, and the
    carriage return is a control byte **this language injected**, so a terminal rewinds and the reader
    sees `eport.txt: No such file or directory` with the path gone from the screen. The one line that
    would name the bug deletes it. **The silent set is exactly five letters** — a component beginning
    `n`, `t`, `r`, `\` or `"` passes, and the other twenty-one are `error[unknown_escape]`: seven of
    twelve realistic path components measured silent. **The seat that reads only the specification
    wrote the bug first try**, before seeing any proposal, and reported honestly that it noticed only
    because the task said *Windows path*.

    **And "the remedy is raw string literals" is an unenumerated option set** (CL-057), corrected
    here. Python spent a decade making unknown escapes stricter — warning in 3.6, syntax warning in
    3.12, error promised — and **it does not help**, because the escapes that bite are the legal ones;
    its own example is `'..\training\new_memo.doc'`, *"a corrupted file name, but no warning"*. A raw
    literal does not help either: it aids the writer **who already noticed**, and that writer was
    going to write `\\` correctly — *"it targets I do not know how to escape this, which is not the
    failure that happens"*. It also has a permanent hole on this exact path, since a raw string cannot
    end in an odd number of backslashes, so `r"C:\temp\"` does not parse. Three routes cost less and
    were never listed: **`"C:/temp"` works today at zero language cost**, Windows normalising forward
    slashes; **one clause in the specification** — *a backslash starts one, so `"C:\temp"` holds a
    tab* — costs about **51 characters** and targets the failure that actually happens; and
    `hero_cstr_nonnull` is already emitted at **every** `cstr` lend, so a lent literal carrying a C0
    control byte is checkable at one existing site with no new syntax. The compiler already refuses a
    **raw** carriage return in a literal for word-for-word the same reason
    (`compiler/lex/literals.hero:104-107`). **None of the three is adopted here** — nobody built the check,
    and separating an intended `\t` from a transcribed one is heuristic and owes its own sitting.
    **Note also that this language has no warning level**: a diagnostic is exit 1 or nothing, so
    "just warn" is not available.

    **The return condition, and it is a boundary condition**: a program in `examples/` or on §1.0's
    closure list whose `cstr` lend carries a path or a pattern wrong at exit 0 — **zero today**, one
    literal with a backslash across the 24 files that declare an `extern` (the count is
    `grep -rl --include='*.hero' extern examples/`, named 2026-09-13 at panel 144 after wart 11 above
    was found saying 22 of the same population), and that one correct — **or**
    the Windows leg landing a real path-taking binding, which turns one-in-twenty-four into the
    common case.
16. **`print` took only half of `WriteLn`** (panel 008, historian). design.md cites Pascal's
    `WriteLn` as the fifty-year precedent for `print`'s forced trailing newline — but Pascal pairs it
    with `write` (no newline) and out-of-string character codes (`#10`), and Oberon-07 uses `0AX`.
    Heroes has neither, so before escapes landed it was strictly weaker than its own cited
    precedent. Escapes close the gap for literals; there is still no way to print without a
    trailing newline.

    **STAYS A WART, dated 2026-09-13 — and it was filed as the wrong kind of thing** (panel 143,
    M-deferral-ledger step 8;
    `docs/panel/143-one-wart-is-an-inconvenience-and-the-other-erases-the-evidence.md`). The entry
    reads as a missing convenience. **It is not one.** The gap is reachable three ways and **two of
    them silently reorder the output**. Measured: `write_file(path: "/dev/stdout", text: …)` writes
    without a trailing newline at exit 0 with zero built-ins and zero spec tokens — and interleaved
    with `print`, source order *label: · value · second: · again* comes out **`label: second:
    value\nagain\n`**, both writes before both prints, exit 0, zero diagnostics, **using only what
    the language ships**. The same happens through C: `stdout` is not nameable
    (`constant stdout: ptr` is `error[ffi_not_constant]`, and since 2026-12-25 `error[ffi_constant_type]`,
    `FILE *` being no `void *`, panel 278's R1), so an author reaches for `fdopen(1, "w")`
    and gets the same reordering. **The cause is not §4.19 refusing `stdout`** — no FFI is involved in
    the first case — **it is two buffers on one descriptor**, and a reader who finds the route finds
    the hazard with it. A wart whose workaround fails silently is not an inconvenience.

    **The route that is safe was compiled**: one `extern`, one `printf` signature, a call-scoped
    `.cstr()` lend, nine lines, `const char *` straight through with no box and no copy, the
    `importc` probe type-checking against the real `<stdio.h>`. **What has NOT been found is a silent
    failure of `print` itself**: every wrong guess about it shows in the output on the first run.

    **The remedy, named and priced rather than left open**: a second built-in `write` at **+5** spec
    tokens for the name and **+17** with prose, or `print` gaining `end: ""` at **+8**. The compiler
    side is one line in the built-ins table **plus renaming a shipped example**, because
    `builtin_name_taken` reserves the name everywhere and `examples/markdown/` would break in the
    same commit. **The return condition**: a corpus program that interleaves unterminated output with
    `print` and is stopped by the reordering — which is now a measured shape rather than a
    hypothesis.

    **Corrected 2026-10-25** (M-rechecked-issues): the first of the two routes no longer
    reorders. Since panel 156's R3 (2026-09-16) the runtime line-buffers stdout
    (`runtime/parts/os.c`, `_IOLBF`), and `write_file(path: "/dev/stdout", ...)` interleaved with
    `print` comes out in source order, `label: value` then `second: again`, to a file and to a
    pipe. The route through C still reorders: `fdopen(1, "w")` and `fputs` print
    `value\nagain\nlabel: second: `. The return condition stands, on that route.

---

17. **A C function that writes through a string parameter cannot be bound at all** (panel 058,
   ratified 2026-08-15). `s.cstr()` is zero-copy over a **refcounted copy-on-write** buffer, so a
   plain `char *` parameter writes into values the program never passed to C — measured, `b = a`
   then `strtok(a.cstr(), …)` changed **both** at exit 0 with no diagnostic, and on a string literal
   the same write is `SIGBUS`. Both are §1.12. The compiler now refuses the spelling at exit 1
   (`ffi_writable_parameter`), and the program is written with `ptr` and a buffer C owns instead —
   which works today, measured on `getcwd`, `strtok`, `putenv` and ncurses `tigetnum`.

   **This is a wart and not a Part 6 row, deliberately.** Three repairs were priced and refused:
   unsharing at `.cstr()` copies at *100%* of call sites, because the ownership pass's `$own` slot
   already holds a second reference — §4.10's own refutation of in-place `push`, and it deletes
   §4.20's zero-copy decision; a distinct mutable-buffer type is Part 7 item 10 verbatim and waits
   for the fixpoint; and doing nothing keeps the corruption. What is left is a real cost, and it is
   named here rather than presented as a design.

   **What would make this row wrong** (§12 — a refusal carries a feature's burden of proof): a
   binding that **the closure list or §4.19's ladder needs** and that requires a buffer whose
   **length Heroes knows**. `malloc` + `ptr` gives no length back, so `snprintf`'s truncation return
   and `readlink`'s no-NUL result have no correct spelling today. One such binding on the critical
   path and the mutable-buffer type stops being a Part 7 wish and becomes §1.0 compiler-need.
   Measured against that bar today: the closure list's only outbound `cstr` are
   `hero_file_read` and `hero_file_write`, both `const char *`.

18. **A `cstr` that C allocated cannot be freed, in any spelling** (panel 059's findings,
   2026-08-15). `free(p: cstr)` is refused by wart 17's own diagnostic — the header says
   `void *`, and C does not promise to leave it alone — while `free(p: ptr)` is
   `type_mismatch: expected `ptr`, found `cstr``, because a `cstr` has no conversion to `ptr`.
   Both reproduced. So `readline`, `strdup` and `sqlite3_expanded_sql` **leak on every call**,
   and the two instruments that would normally say so are silent: `--sanitize` and
   `hero_runtime_check_leaks()` both report nothing at exit 0, because the block belongs to C
   and neither looks there.

   The two halves arrived from opposite directions and that is worth recording: the refusal is
   **new** (wart 17, the same day) and the missing conversion is **old**. Closing half a door
   is how this became reachable.

   §4.19 already names an ownership vocabulary as future work, and this is the program that
   makes it concrete rather than anticipated.

   **What would make this row wrong** (§12): a binding on §4.19's ladder or the closure list
   that must free what C allocated. Measured today: the closure list's `extern` group returns
   `HeroStr` and `int64_t` and allocates nothing the program owns, and `examples/sqlite`,
   `examples/curl` and `examples/raylib` all bind only functions whose results C keeps. One
   binding that must free, and the vocabulary stops being future work.

19. **A C callback's parameters can be spelled for 16% of the callbacks in one real header**
   (panel 112, 2026-09-05, measured over `sqlite3.h` itself rather than over a sample). Panel
   111 R4 made a Heroes function a legal `extern` parameter; what it did not do is give the
   callback's OWN parameters the vocabulary C requires there. **The cause is C and not this
   emitter**: a pointer type converts at a call site, and inside a function-pointer type the
   types must be *identical*. Measured both ways the same day — `@result: ptr` against C's
   `char ***` builds at exit 0 as a direct parameter, because the emitter writes a
   `(void *)` cast, and the same `char **` inside a callback is a hard error where no cast
   exists.

   **The causes, in measured order over 106 distinct callback signatures — 153 unspellable
   parameter occurrences:**

   | cause | occurrences | callbacks a spelling would unlock |
   |---|---|---|
   | a pointer to a struct the header declares | **102** (66.7%) | **+64** |
   | a pointer to a scalar | 26 (17.0%) | — |
   | a pointer to a pointer (`char **`) | 18 (11.8%) | +14 |
   | a `const` pointee that is not `const char *` | **4** (2.6%) | **+1** |
   | an opaque typedef | 3 (2.0%) | — |

   Cumulatively: **17 of 106 bind today**, 18 with a `const` spelling, 82 with a
   pointer-to-header-record spelling, 96 with pointer-to-pointer as well.

   **A fifth cause is a grammar refusal rather than a vocabulary one**, and no proposal on
   panel 112's table reached it: `(function(i32, @out: i32) -> i32)` is
   `expected_function_type_params_close`. An out-parameter inside a callback is **26**
   occurrences in `sqlite3.h` and it is raylib's `LoadFileDataCallback`.
   **Corrected 2026-11-26** (panel 261's ffi-pragmatist and critic): the code was `expected_type`
   at the `@`; since panel 261's R1 a function type carries `@` and `lent`, and its R4 refuses a
   mark in an `extern` callback's type, `ffi_type`, until the thunk C calls clears and checks each
   slot's handles, refuses a null slot and an overlap naming the callback, writes `const` for a
   `lent` slot, and hands C a twin where a function's slot and the type's differ by it. The
   counts above were not reproduced by that sitting: over `sqlite3.h` 3.54.0, clang's own AST of
   it, **112** distinct callback types, **92** of them only a struct's field (the vtables no
   binding fills) and **20** an API function's parameter, **15** of which bind today by the
   classification and **17** with the marks, the two an `@` adds reading one element of an array;
   the method that read 106 and 153 is not in the record.
   **Corrected 2026-12-24** (panel 278, ratified 2026-12-25, defect 3345; a handle in a callback run on
   macOS arm64, Linux arm64 and x86-64, and Windows): two of the causes in the table have a
   spelling today, a handle. A pointer to a struct the header declares is `record S tag s`; a
   pointer to a scalar is a `tag` over its typedef, `record Bytes tag uint8_t` for `unsigned char
   *`. A `const` pointee other than `const char *` and a `char **` take one `typedef` in a header
   of the program's own. And `@result: ptr` against C's `char ***`, above, is refused since that
   sitting's R1: `ptr` is `void *` alone wherever C hands the program a pointer. The table's
   counts are not measured again.

   **The order matters and this row exists to fix it.** The sitting was convened on `const`,
   because `qsort` is the callback a reader meets first, and `const` is the **fourth** cause by
   frequency. A wart that names the smallest cause funds the wrong milestone. What `const`
   alone buys, measured: `qsort` and `bsearch`, and **not** `nftw`, whose block is a
   `const struct stat *` **and** a `struct FTW *` that is not const at all.

   **What is NOT a hole here**, each measured at the same sitting and each easy to assume
   otherwise: a header struct passed **by value** into a callback already works, because panel
   060 makes a group `record` the header's own type and C sees identity; `const char *` is
   already `cstr` exactly; and `sqlite3_exec` binds today through **28 lines of `static inline`
   in a header the group names**, with no build rule. `va_list` is unreachable by any pointer
   vocabulary at all — it is `char *` on arm64-apple, `struct __va_list_tag *` on x86_64-linux
   and a **struct by value** on aarch64-linux, so raylib's `SetTraceLogCallback` stays
   unbindable whatever this row grows into.

   **Why a spelling did not land** (panel 112 R1, and it is four independent measurements):
   a new `Ty` case is **173 `non_exhaustive` errors across 49 files**, which Part 5's own test
   makes core rather than sugar; the cheapest spec wording is **+13** of 266 tokens of headroom
   and the full vocabulary **+49**; `compiler/` binds **zero** callbacks, so Principle 0's
   compiler-need branch fails; and a `const` spelling is not checker-only — the qualifier
   propagates into the body, and the cheap implementation that casts it away compiles clean
   under all fourteen flags while writing through memory C promised was read-only, at exit 0.

   **What would make this row wrong** (§12): a binding on §4.19's ladder or the closure list
   that needs a Heroes function value in a callback slot this vocabulary cannot spell.
   Measured today: `compiler/`'s four `extern` groups declare 14 functions, every parameter a
   `str`, `cstr`, `i64` or `@i64`, and **not one callback**; no shipped example is blocked.
   One such binding and this stops being a wart and becomes §1.0 compiler-need — and the route
   it must take is then the one panel 112 R6 records, a qualifier field on the function type
   that already exists (**2 edits in 1 file**, measured) rather than a new `Ty` case.
   **Made a fact by panel 261's R1, 2026-11-26**, as a run of marks on the existing case: the
   field was two edits, and every pass that builds, compares, lowers or prints a function type
   learned it, 25 modules of `compiler/`.

20. **One copy of a value holding a `ptr` can free what every other copy holds, at exit 0**
    (panel 145, 2026-09-13; defect 031, filed at panel 139 and **still open** while this entry
    stands). `record Holder { cell: ptr }`, a copy, `free(h.cell)` through the copy inside a
    function that takes its `Holder` **without `@`**, then a write through the original's own
    field: build exit 0, run exit 0, both prints reached, and `--sanitize` reports
    `heap-use-after-free, WRITE of size 8` naming the Heroes line — on Darwin and on Linux. The
    cost is stated here in the present tense because it is the language's present behaviour, and
    §4.10 already places it outside the guarantee: *§4.19's `ptr`/`cstr` sits outside the
    guarantee*, and §4.19 says *free it explicitly*. **The remedy today is `--sanitize`**, which
    names the line. **The remedy priced and scheduled** is a consume mark on a C parameter — one
    word that is **not** `owned`, since `owned` means *C hands you this and the compiler frees
    it*, the opposite direction — with the rule *consume through a borrowed parameter is
    refused*, which refuses the shipped reproducer as written at the line that frees, and refuses
    **2 of 17** correct calls in `examples/ledger/db/sqlite.hero` (`closed(db: Db)`,
    `finalized(statement: Statement)`), both repaired by `@`; 120-200 lines in a new checker
    module, `ast.hero` and `fmt.hero` at ceiling, zero C-side consequence. **What no mark catches
    is the class**: the copy `b: Holder @ a`, whose refusal is an affine handle — core by §1.7 and
    the Part 6 borrow-checker row's territory — so **this wart's class is refused by transitivity
    and the affine handle is owed a priced count** at the prototype step. **Why a wart is admissible
    for a §1.12 violation at exit 0**, since the completeness critic asked and nobody else had:
    only where this document already places the operation outside the guarantee, and only while
    the cheapest guard is being built rather than argued about — CLAUDE.md § Precedence ranks
    robustness above Principle 0 and says a guard that closes a corruption class lands with its
    cost measured. **The return condition, dated 2026-09-13**: a prototype of the rule at ≤ 150
    code lines refusing the reproducer in `heroes check`, at which point the mark ENTERS and this
    entry records where; or the author ratifying this wart as the final answer with that measured
    cost in front of them, at which point defect 031 closes on it.
    **THE CONDITION WAS MET THE SAME EVENING** (M-handle-verdict step 5, 2026-09-13). `consumes`
    on a C parameter entered with the rule *a call that ends a value's life may not be handed one
    the caller borrowed*, **114 code lines** in `compiler/check/consuming.hero`, and the reproducer
    above is `error[consumed_borrowed_handle]` on the line that frees. **The wart STAYS, and what it
    states now is exactly the half the rule does not reach**: repaired to `closed(@h: Holder)` the
    program compiles again, a copy made BEFORE the call still holds the freed address, and
    `--sanitize` still reports `heap-use-after-free` — measured after the repair rather than
    assumed. That remaining class is the affine handle, core by §1.7 and Part 6's borrow-checker
    row's territory. **And that row's falsifier fired on this mark**: it refuses **2 of 17**
    functions in the shipped binding against the 13 of 17 the row named, so the row's ground moved
    from soundness to cost on the same day. **A cost the sitting did not price**: the mark
    PROPAGATES — `@` on two wrappers obliged every caller to hold a cell rather than a binding,
    **24 lines across `examples/ledger/`** for two marks, with output byte-identical.
    **NARROWED AT PANEL 177, 2026-09-25 (defects 077 and 088), and the `--sanitize` sentence above
    is corrected here.** Two things now catch what this entry said nothing caught. A call that ends
    a life POISONS the place its argument was read from, the binding, the `@` cell's field, the
    fixed array's element, when the set's count reached zero and unless an `@` argument of the same
    call writes that place, with an address at the start of 64 KiB the runtime maps with no access,
    so C reading or writing through it faults and the runtime names a dead handle; every crossing of
    a handle into C is checked, arguments with their fields and elements, a callback's result, an
    in/out cell, and `==` on a dead value aborts. And the runtime REMEMBERS the address itself, so a
    copy made before the call is refused at its first crossing, until C hands the address out again
    or 2^20 = 1,048,576 more lives have ended, in at most 16 MiB (20 for the instant its index
    doubles; `runtime/parts/alloc.c` states the bound, and a copy is refused through 1,048,575
    later ends). Measured: the five reproducers of that sitting and the four copy shapes of its ffi
    seat's `sqlite_copies` abort before C on this Mac, plain and under `--sanitize`, as
    `tests/golden/run/dead-*` pin. **What stays, narrower**, each pinned at exit 0 by a
    `tests/golden/run/limit-*` case so that the day it moves this paragraph is what changes: a copy
    made before the call that reaches C after C has handed its address out again, because the reuse
    cleared the mark and the address IS a live handle now, outside `--sanitize`, whose quarantine
    keeps a freed address from coming back on the system allocator, so the dead set catches the
    copy there too; the same copy read after the window, once a million other lives have ended;
    and a handle C keeps across the release. C's own later use of that one is seen by no crossing,
    and when C hands it back, to a callback or as a `borrows` result, the crossing sees the address
    and must clear it, since C handing out a node of its own at an address the program just gave
    back arrives the same way and refusing it would refuse a correct program (the landing's
    skeptic, 2026-09-25, probes `e4` and `cb_reuse`); over a real allocator `--sanitize` reports it.
    *The remedy today is `--sanitize`, which names the line* was true of this entry's own
    reproducer and false of handles given to a real library: ASan checks reads in instrumented code
    only, and the four `sqlite_copies` shapes exit 0 under it over real SQLite (the ffi seat,
    reproduced on Darwin and Linux arm64).

## Part 9 — Low-level access, when the time comes

The historical answer to this exists and almost nobody knows it. **Oberon** is a small, safe language
with no raw pointers — and Wirth wrote an entire operating system in it. How? By putting *all* unsafe
operations in a pseudo-module called `SYSTEM`. Any code touching the low level had to import it,
visibly, at the top of the file. **Modula-3** did the same with `UNSAFE` modules, Rust with `unsafe`,
Zig with `@ptrCast`.

The principle: **low-level access is a marked, bounded region, not a scattering of features.**

```
use raw

function read_u32(b: [i64], off: i64) -> i64
    return raw.load_u32(b, off)
```

Everything that breaks the guarantees goes in `raw`: pointers, load/store at offsets, casts. Outside
it, the language is unchanged. And because the import is **visible at the top of the file**, locality
is preserved — you know immediately whether a file is dangerous.

Note this requires modules (deferred item 4) and, for anything serious, sized integers (deferred item
10).

**OVERTAKEN, corrected 2026-09-13 rather than deleted (panel 140, CLAUDE.md §14: a record is
corrected underneath).** Both preconditions landed on **2026-08-12** — modules at
M-module-namespace, sized integers at M-sized-integers — and nothing noticed, which makes this the
fourth item of M-deferral-ledger whose stated condition expired in silence. **The thesis above is
false of this language, and the reason is written two thousand lines up in this same document.**
§4.10 names the exception in so many words — *"§4.19's `ptr`/`cstr` sits outside the guarantee"* —
while the paragraph above says everything breaking the guarantees goes in `raw`, **pointers first**.
§1.11 decided between them before either was written: everything a program reaches of the platform
comes from C, so a pointer appears in every binding, and a mark every binding carries carries no information. Measured 2026-09-13:
**56** extern declarations mention `ptr` across **37** files, and `ptr` escapes an `extern` group in
a program's type position **11 times in 2 files**, both of them SQLite bindings — so the region
would mark almost everything and bound almost nothing.

**Re-measured 2026-09-14 (panel 146), and the second figure is now ZERO.** The escape count of 11
reproduces exactly against `git archive 00fb6c01`, the last commit before the handle form: five in
`examples/sqlite/main.hero` and six in `examples/ledger/db/sqlite.hero`. After the form and after
panel 146 narrowed `@tail` from `ptr` to `cstr`, **no `ptr` escapes an `extern` group anywhere in
`examples/`**, and the eight that remain are all inside one. **The direction strengthens this
refusal rather than weakening it**: a region whose purpose is to fence the dangerous operations now
has nothing outside a group to fence. **The first figure is corrected as a QUESTION rather than as a
number**, because it could not be reproduced under any reading — the unit as this sentence states it
measures 58 declarations across 24 files at that same commit, and 38 across 24 today, while a
looser reading gives 69 across 98. The declaration count is within two and the **file count is off
by thirteen**, so the two halves of the original sentence were counted with different rulers and
neither ruler was written down. That is CL-017's shape and panel 144's own finding one sitting
earlier: **a number whose unit is not written down cannot be re-measured, so it never expires — it
just stops being checkable.**

**What a `raw` region could still have bounded is load/store at offsets and casts, and this tree
contains zero of either**, so there is nothing to move: the item was an addition wearing a move's
clothes. The panel also compiled this Part at its word — since it offers load/store on byte arrays
rather than an opaque handle type, a handle becomes an `i64` slot, and a swapped handle then exits
139 with **both sides spelled `i64`**, which is defect 029 made worse rather than better.

**The principle survives the design, and it is already implemented twice.** Heroes bounds a
dangerous type **by a per-declaration diagnostic** rather than by an import line:
`error[cstr_in_a_record]` confines `cstr`, `unsupported[pointer_element]` confines `ptr` inside
containers — no module, no `use` line, and **nothing a file can rename away**, where `use raw as x`
would let it. That shape also reaches a `ptr` in a file with **no `extern` group**, which a
file-level mark cannot. Generalising it is **M-handle-verdict's**, and the three defects open on
2026-09-13 are the three things `ptr` does not carry: a pointee type, identity, ownership.

**On the web, be honest with the author:** it is far away. Frontend requires a wasm target, the
emitted C compiled to wasm, which breaks the native-FFI premise for a program that binds a native
library (Part 2; until 2026-12-03 this sentence said *a wasm backend*, panel 265).
Backend requires concurrency, plus sockets, TLS, HTTP and an ecosystem. One bright spot: **JSON is an excellent fit** — a JSON value is literally a `variant` with
payload, and parsers come out well in this language. But it is a library you would write yourself,
like everything else. The web will arrive through the FFI or not at all, and forcing the language
toward it now would break the simplicity that is its only competitive advantage.

---

## Part 10 — Build order

Core first, sugar second — and Part 5 tells you which is which. **After each step there should be
something runnable or inspectable.** A compiler that compiles `1+2` and executes it teaches more
than six months of design on paper.

1. **Lexer** with rigid indentation (indent/dedent tokens, tab rejection, semicolon insertion),
   character literals, `#` comments retained for the formatter.
2. **Parser** to AST: the four entities, `=` and `@`, expressions with correct precedence.
   `???` as an AST node from the start.
3. **Pretty printer.** Early, because error messages need it and the canonical formatter is it.
4. **Resolver**: name binding, scoping, no shadowing, unused-variable errors, order-independent
   top-level.
5. **Bidirectional type checker**: `record`, `variant` with payload, `match` with exhaustiveness.
   **Rich error messages from day one** — not retrofitted.
6. **Lowering** to a three-address internal IR with explicit basic blocks. This is the heart. Flatten
   every expression into temporaries; reduce control flow to labels and conditional jumps. Pass
   order matters: named-argument checking (§4.9) runs **before** monomorphisation, or generic
   collapse (`A := B := i64`) spuriously triggers the same-typed-argument rule.
7. **C emission from the IR** — `goto`+labels, prototypes and topologically-sorted typedefs,
   the mangler, `#line` from day one, the `-Werror` set, `hero_unreachable`, and the double-emit
   determinism diff (green forever after). **First running program.** Celebrate here.
8. **Sugar layer**: `if`, `for x in xs`, UFCS, `T?` with `?` / `.must()` / `.default()`.
9. **Value semantics with copy-on-write**: the **ownership pass** (refcount insertion in lowering,
   visible in `--dump-ir`, cleanup chains on every exit edge), the **type-descriptor pass**
   (per-type `copy`/`drop`/`eq`/`hash`), and the C runtime — goldens run under
   `-fsanitize=address,undefined` from here on.
10. **Functions as values.**
11. **Generics by monomorphisation.**
12. **`???` output**, `test` runner, `assert` with source text, `outline`.
13. **The library written in the language**: `map`, `filter`, `fold`, `range`, `join`.
14. **Modules — the namespace, and only the namespace.** Qualified cross-module names, one module
    string per declaration through the mangler, the library as an ordinary module — emitted as
    **one whole-program `.c`**, exactly as a single file is. The closure list says *modules*; it
    never says translation units, and one `.c` per module with prototypes across them and a
    per-module cache is a **build architecture**, priced at 2–3× the namespace and deferred to
    step 18 (panel 030 R1). Ordering note: this step precedes the FFI, which reverses revision 2's
    order and is the author's call, taken with the panel's dissent on the record.
15. **FFI**, and one real C binding. **SQLite is the right acceptance test**: pure C, clean header,
    immediate value — and now cheap, since clang verifies the declarations (§4.19). If
    `sqlite3_open`, a query and a close work without you having written a stdlib, the architecture
    holds. This step also **decides the route** for the closure list's last three rows — file I/O,
    `args()`, `exit(code)` — because they do not bind as plain `extern`s: `void exit(int64_t)`
    against `void exit(int)` is `conflicting types`, and the boundary lacks `c_int`, `size_t` and
    `const` (Part 7 item 10, panel 030 R3). Whichever route wins pays its measured spec cost.
16. **A probe before the port.** One representative file — the lexer — ported to Heroes for real,
    to measure what self-hosting still lacks *before* committing to the whole port. It reports
    blockages, not wishes: a form whose workaround compiles is deferred by default, because the
    workaround compiling is the proof that the compiler did not need the form.
17. Then the port to Heroes, finished by the **fixpoint**: A builds `B.c`, B builds `C.c`, `diff
    B.c C.c` empty, clang version pinned and recorded. The bootstrap compiler is archived here.
    (Closures, being off the closure list, wait for the fixpoint. **They waited, they were judged
    on 2026-09-08, and they are refused** — panel 119, the row in Part 6. The sentence is left
    because it records what step 17 was for: the fixpoint is what made Part 7 admissible, and the
    first item it admitted was the first one it refused.)
18. **Separate compilation** — one `.c` per module, prototypes across translation units, the
    per-module cache. After the fixpoint, and never before it: the cache is where §4.19's
    guarantee dies quietly, since a caller in another translation unit sees a generated prototype
    rather than the header, and a cached object stops re-running the check the guarantee *is*.

**Golden tests from step 1.** A directory of `.hero` files each with expected output, plus a script
that compiles and diffs. This is the only thing that makes it possible to evolve the language without
silently breaking it.

**Write the spec in condensed English early — around step 7, not at the end.** It is the control
instrument: if it doesn't fit in 16384 tokens, too much has been added, and you find out in an hour
instead of three months. Count it with a real tokeniser, not by estimation — the BPE vocabulary
contains arbitrary choices nobody predicts.

---

## Part 11 — Measurement harness

Build this. It is what separates this project from an opinion. Methodology hardened by panel 000
(the LLM-ergonomics review: "revision 1's numbers would have been meaningless").

**The control arm.** Every trial runs against `heroes check` *and* `heroes check --permissive` —
the same compiler with the thesis-bearing checks disabled (`_` on variants allowed, positional
same-typed arguments, non-exhaustive `match`, unused variables tolerated; *no mandatory type on
`@` declarations* stood in this list until 2026-10-16, a check panel 209 retired on 2026-10-10
when a cell's type became inferred). Same model, same spec size, same unfamiliarity, opposite design choices: the
only comparison that isolates *design* from training-data familiarity. Without it there is no
falsifiable claim. **A third category stays in the control arm** (panel 192's R4, ratified
2026-10-05): a rule a program with a meaning breaks, kept because it guards what the person
READING the source sees rather than adding the thesis, as panel 066's raw carriage return was the
first. A raw control character, bidirectional control, U+2028 or U+2029 in a string or a comment,
and the one spelling of a character by its code, are refused under `--permissive` as without it;
`compiler/diag.hero`'s `is_thesis_rule` says so beside its list. **That list held no
`non_exhaustive` until 2026-10-16** (issue 2078, the author's answer *4a*): both arms refused a
`match` missing a case, so every measurement before that day credited exhaustiveness with nothing,
`drop-case` reading 133 of 133 killed under `--permissive` as under `check` (measurement 024, and
again on 2026-10-16 over the same 120 programs); from that day the control arm reads such a `match`
as a language without the rule does, and `drop-case`'s control-arm column is the thesis's own.
**And the control arm builds and runs** (panel 226, 2026-10-20, provisional pending the author's
reading): `build --permissive`, `run --permissive` and `test --permissive` take the flag
`check` alone took until that day, and every one of the 27 dropped rules has a runtime meaning the
binary performs, pinned row by row in `tests/golden/control/`'s running cases, or a refusal the
table names; a `match` reaching a case no arm names aborts with `panic: this match has no arm for
<case>`, never with the runtime's *this is a compiler bug*. Until then nothing had ever built a
permissive binary, and the control arm could judge a program and not run it, so metrics 2 and 4
were not measurable in it.

1. **Token counting.** With **two vendored BPE tokenisers** (Anthropic's legacy `claude.json` and
   `cl100k_base`), pinned by sha256 and read offline — no API key, no network. The **maximum over
   instruments binds** and their spread is published with every run: one instrument cannot detect
   its own drift, and two disagreeing is the honest error bar. Measured on frozen spec v0 the
   spread is 59 tokens (3%), not the order of magnitude this document once feared: an earlier
   revision claimed `tiktoken` "undercounts Claude tokens 15–20%", which is unsourced and was
   contradicted by measurement — `cl100k` counts 3% *above* Anthropic's own legacy tokeniser on
   this document (panel 011). **Count declarations separately from uses** (verifies §1.5's
   asymmetry) and **punctuation separately from the rest** (settles whether braces/parens are 3%
   or 15%). The §1.6 budget is checked against the spec.
2. **First-try rate and 4. Turns-to-green, one instrument** (panel 226, 2026-10-20, provisional
   pending the author's reading; `tests/harness/thesis.hero`). Spec → model → program → graded by
   black-box hidden cases (arguments and input files in, stdout and exit code out). One generation
   per (task, sample), judged by three arms: **strict** (`check`, the full message), **strict-brief**
   (`check --brief`) and **control** (`check --permissive`, built and run with `build --permissive`,
   each of the 27 dropped rules given a runtime meaning pinned in a table, above). From turn 2 the
   conversations fork from that generation, append-only, with the same feedback in every arm: the
   compiler's message on a refusal; the visible example's observed-against-expected on a program
   that compiles; the hidden cases never. Capped at 5 turns; non-convergence counted. Three failure
   classes: refused at compile time, failed loudly at run time (a `panic:`), **silent** (exit 0,
   wrong output); the thesis is measured on the third. **One primary, pre-registered at the
   freeze**: `green@3`(strict) − `green@3`(control) on Sonnet 5.5 in the `spec` context, a cluster
   bootstrap over tasks for the interval and McNemar's mid-p over the discordant pairs (the exact
   conditional p beside it, never the primary), three outcomes named before the run (confirmed,
   falsified, inconclusive); everything else exploratory. `green@k` is *solved by turn k*, not Chen
   et al.'s pass@k, which is reported apart on the turn-1 samples, and Olausson's pass@t beside it
   from the usage recorded. **n is fixed: 40 author-written held-out tasks plus 20 in reserve, 3
   samples each**, 10 assistant-written tasks in clear for the trial; the power is declared unknown
   and the inconclusive outcome stands named before the run, since the trial (measurement 050) found
   no discordant pair of 90 and so no discordance to size n on (the author's reading of panel 226,
   2026-10-21, R8 corrected; until then *n from the trial's measured discordance and intra-task
   correlation*); a task's prose pins, or a hidden case covers, every choice point a blind
   reader found (the argument count, an unreadable input, the trailing newline, CRLF, a name's
   characters, signs and leading zeros, overflow, the order of ties, every malformed input's exit
   code). Contexts: `spec`; `none` (the task alone, read against each model's declared cutoff,
   June 2026 for the four listed, before the repository's publication on 2026-09-08); variants by
   path. Models: Haiku 5.5, Sonnet 5.5, Opus 5.5, Fable 5.1 as ceiling, the provider's default
   effort each, pinned ids with `created_at` and declared cutoff; a non-Anthropic model through its
   API when a key exists; `claude -p` and `codex exec` as a `harness` transport in a table of their
   own, every tool denied, on the assistant's tasks alone until a provider page documents that the
   transport's prompts do not train and that unattended use on that plan is permitted. **The thesis
   measured is the API's number.** The held-out tasks live in this repository sealed (`openssl enc
   -aes-256-cbc -pbkdf2`, three archives, three keys), with a README naming the licence, the
   delivery register and the opening trigger (within 30 days of the first `v*` release tagged after
   the held-out run, or of the suite's being declared burned), a suite GUID and a per-task GUID as
   canaries with a probing protocol, and a CI job that decrypts under a reviewed secret and prints
   counts and digests alone. Provenance per run: spec sha, compiler sha and `sources` key, the
   template's sha and the request layout's sha (two, since a `system` block and a user turn count
   the same tokens and are not the same prompt), suite sha, model, effort, parameters, cutoff,
   harness versions, per request the id, timestamp and usage; §1.2's *program tokens* read by
   `count_tokens` on the extracted program, never from `usage.output_tokens`, which holds the
   thinking.

   **Until 2026-10-20 this item read**: *Spec → model → programs → count. Two gradings, both
   reported: compile rate (from the type checker's arrival) and tests-pass rate (from `test`'s
   arrival; §4.18: compiling is not working). 20 frozen tasks × 5 samples, Wilson intervals;
   frozen, hashed prompt templates; API-only, single-turn, spec-only context: the measured model
   co-designed this language, so it never sees this document or the repo. One non-Anthropic model
   as robustness.* The two gradings stay as the turn-1 columns, the Wilson interval stays on every
   per-arm column, and the single-turn spec-only context is the turn-1 row of every conversation.
3. **Silent-error rate.** Mutation operators as *data* (swap same-typed args, drop a variant case,
   forget `@`, mutate an undeclared name, typo an identifier), applied mechanically to the golden
   corpus; per-operator kill rate. Deterministic, free, no API needed.
4. **Turns-to-green**: measured by item 2's instrument since 2026-10-20 (panel 226), as the turn
   at which a sample's hidden cases first pass, capped at 5 with non-convergence counted apart, and
   as tokens-to-green beside it. **Until that day this item read**: *Given a broken program, how
   many exchanges to make it compile; capped at 5, non-convergence counted separately. Measures the
   rich errors, otherwise unfalsifiable.* The rich errors are what the strict-against-brief arm now
   measures.

   **Corrected 2026-09-09, and this clause is the root cause rather than a symptom** (panel 123).
   The offline commitment above stands and is right: no gate here ever touches the network. What was
   wrong is the sentence calling the undercount claim unsourced. It is sourced now — Anthropic's own
   documentation says not to use `cl100k_base` for Claude — and measured:
   **+27.5%** on `spec/heroes-spec.md` and **+33.4%** on `CLAUDE.md`
   (`docs/measurements/023-the-instrument-was-not-the-readers.md`). The error in the reasoning is
   visible in the sentence itself: it compared two instruments **neither of which is a Claude
   tokeniser**, found them 3% apart, and concluded the vendor was wrong. Two instruments agreeing
   tells you nothing about a third. **So the maximum over instruments no longer binds** — it is a
   lower bound, published for its determinism — and one pinned model id does, recorded with its date
   (panel 123 R3). The spread stays published and is no longer called an error bar: the honest
   figure beside it is the **967**-token gap between two live Claude generations, against the 78 this
   clause was quoting. And vendoring pinned the wrong half: `expected_hash` content-addresses the
   ranks, while `pat_str` — the regex that decides where text splits — lives in library code and was
   edited twice under the fixed name `cl100k_base`.

Every measurement records provenance: spec sha, compiler sha, model id, prompt sha, suite sha.
Never diff runs with different compiler shas unless explicitly flagged — a stricter checker lowers
first-try rate with zero language change. Re-run after every significant change; change one thing
at a time. The pre-amendment v0 baseline is taken before any panel amendment lands.

---

## Appendix — Historical grounding

The design is not invented from nothing. Where each piece comes from, so that departures are
deliberate:

- **Wheeler, 1951 (EDSAC)** — the subroutine. Why `subroutine` means "returns nothing" in the
  FORTRAN/Pascal tradition, and why we don't use the word.
- **Church, 1930s** — `->` for function types, via ML, Haskell, Rust, Swift, TypeScript, Python type
  hints. The single most familiar piece of syntax in existence; kept unchanged. Also why `->` and
  `=>` are *not* unified: one lives in types, one in terms, and each has exactly one meaning.
- **Pascal / ML** — `record` and `variant` as the product/sum pair; *variant record* is the direct
  ancestor of tagged unions.
- **Wirth** — the Oberon report at sixteen pages as the calibration for spec size; Pascal-P4 at ~4000
  lines as the self-hosting target; the `SYSTEM` module as the model for bounded unsafety.
- **Modula-3 `UNSAFE`, Rust `unsafe`, Zig `@ptrCast`** — the same bounded-unsafety pattern.
- **Cyclone** — references restricted to function parameters only, eliminating lifetime annotations.
  Promoted from a note to a load-bearing precedent: it names the discipline (**the Cyclone rule**)
  the Rust bootstrap compiler is written in (§3.4), which is also why the port to Heroes is
  mechanical.
- **Hylo / Val** — mutable value semantics: memory safety without a borrow checker. The direct
  ancestor of Part 4.10, and the current research frontier for exactly this thesis. The specific
  insight Heroes depends on comes from here: **if values are never aliased, reference cycles cannot
  be constructed, so reference counting is complete without a cycle collector.** That is not a
  compromise — it is the reason the whole design is small.
- **Swift** — `inout` (our `@` parameters), copy-on-write, leading-dot variant syntax. The most
  direct precedent and the most reassuring one, because Swift is not a research language: `struct`,
  `Array`, `Dictionary` and `String` are value types with copy-on-write over reference counting,
  mechanically what §4.10 describes. The difference is that Swift *also* has `class`, with shared
  reference semantics, and therefore inherits everything Heroes escapes — cycles, `weak`/`unowned`,
  and an atomic counter to make sharing thread-safe. **Heroes takes the half that works and declines
  the half that generates the complexity.**
- **Go** — `gofmt` and canonical formatting; documentation by adjacency; unused variables as errors;
  semicolon insertion; shipping without user generics for a decade; adding type aliases five years
  after 1.0.
- **Zig** — tests in the source file; `[:0]u8` NUL-terminated slices (our string design).
- **Erlang, 1986** — immutability plus message passing chosen specifically for concurrent systems,
  enforced absolutely, in systems with famously long uptimes. The reason value semantics leaves the
  concurrency road open. The relationship to Heroes is close but **the motive is inverted**, and the
  inversion is the instructive part: Erlang removes sharing *for concurrency* — isolated processes,
  a copy per message — while Heroes removes it *for local readability* — copy-on-write, sharing
  freely at the physical level as long as nobody writes. Same principle, opposite engines. Erlang
  pays copies always and buys isolation; Heroes pays copies only on mutation and buys the absence of
  aliasing bugs. One correction to the folklore, load-bearing for Part 7.13: Erlang does **not** copy
  every message. Refc binaries (over 64 bytes) and literals live in a shared area with a reference
  count and travel as a pointer, so the boundary copy is not absolute even in the system that made
  isolation famous —
  [erlang.org](https://www.erlang.org/doc/system/eff_guide_processes.html),
  [binary handling](https://www.erlang.org/doc/system/binaryhandling.html).
- **Nim** — promoted from a note to a primary source now that the backend is C: the `importc`
  pragma is the adopted FFI mechanism (§4.19), the per-module compilation cache is the model for
  `build/`, and `nim r` is the model for `heroes run`. Also `proc` vs `func` as the resolution of
  the purity-connotation problem; and as a cautionary tale, a compiler that is simple to *use* and
  enormous to *implement* — the standing rule is **copy Nim's surface, never its implementation**.
- **Odin / Jai** — uniform declaration syntax; `proc` as umbrella.
- **Lua / Nelua / Pallene** — the "Lua but compiled" precedent, and the lesson that the single
  heterogeneous table must be sacrificed because boxed values make every C call require marshalling.
- **Ruby** — the DSL *reading rhythm* (named blocks, named arguments, dot chains) is worth taking;
  the *mechanism* (`method_missing`, `instance_eval`) is the worst possible case for locality.
- **APL / J / K / BQN** — cited twice, in opposite directions, and the split is deliberate. Against,
  on *notation*: the empirical evidence that ultra-compact notation fails for LLMs, and not only for
  lack of training data. In favour, on the *value model*: sixty years of value semantics over whole
  arrays, with no aliasing and no references in the surface language — and K's descendant kdb+ holds
  10 of the 17 STAC-M3 Antuco benchmarks and 9 of 10 Kanaga, the financial industry's own
  time-series suite, which is the evidence that §4.10's model is not what makes a language slow.
  What they establish for Heroes is that *transforming whole values* is a complete programming
  style, not a restricted one.
- **R / MATLAB** — copy-on-write value semantics for the core data structures, and jointly the
  dominant languages of statistical and numerical computing for decades: millions of programmers who
  never needed a mutable reference to do real work. They also document the failure mode honestly,
  and it is *exactly* Heroes': both are slow when someone writes element-at-a-time loops over shared
  structures, which is the same O(n)-per-mutation bill §4.10 declares. Precedent and warning in one
  entry.
- **Idris / Agda** — typed holes, here repurposed from proof assistants to code generation.
- **Rust / Elm** — the demonstration that error message quality transforms the experience; here
  aimed at a different reader.
- **Unison** — code stored as an AST with names as labels; the origin of the two-representation idea
  that was explored and ultimately dropped in favour of a single readable syntax.
- **cfront, Nim, Vala, Chicken Scheme, Cython, early Haskell** — the C-emission lineage, now the
  *chosen* backend (§3.1, panel 001): historically the dominant technique for languages built by few
  people.
- **Bidirectional type checking** — the modern consensus over global Hindley–Milner, chosen here for
  error locality.

---

## Appendix — A complete example program

This is the acceptance target: a lexer, parser and evaluator for arithmetic expressions with
variables. If the language can express this, it can express its own compiler. Note this is written in
the *current* syntax and has not been validated by any implementation — treat discrepancies as bugs
in this document, and flag them.

**Discrepancies resolved (panels 002/006, decided 2026-08-03; a twelfth found by the checker
itself at M-checker-core, 2026-08-04 — `tokenize`'s own `return out`):** the `T`-where-`T?` sites are now
written `ok(...)` — twelve in all: the six originally flagged (`factor`'s `.num`/`.variable` arms,
`group`'s `return inner`, `term`'s and `expression`'s `return first`, `lookup`'s tail) plus five
more found when applying the rule exhaustively (`term`/`expression`'s variant-construction
returns, `sum_of`/`product_of`'s `return tot`, `evaluate`'s `.num` arm). `main`'s
`print(c, " = ", v)` is legal under panel 006's contract (compiler form, `str`/`i64`/`f64`/`bool`
arguments, no separator, one trailing newline). Still open here: `lookup` keeps the
test-then-`.must()` sentinel §4.9 wants gone — `has(m, k)` was struck at panel 026 and the shape
survived it as `!env[name].is_err()` followed by `env[name].must()`, which is the same double
lookup under a new spelling — and the `err` payload (`e.code`, `e.msg`) is a
built-in shape (§4.6), not a user-declared record — the spec states its two fields and nothing
more.

**Flagged 2026-11-15, defect 2548:** `read_number` below multiplies before it checks, so a literal
past `i64`'s range aborts the program at exit 134; the example under `examples/calculator/`
returns `i64?` from it since that repair, checks each digit before multiplying and fails
`does_not_fit` naming the whole number and its position, `tokenize` passing the failure on with
`?`. The code below keeps the older shape until it is rewritten whole and validated, as this
appendix's own rule asks; the example's headers name this difference.

**Flagged 2026-11-15, defect 2567:** `sum_of` and `product_of` below add and multiply before
they check, so a sum or a product past either end of `i64` aborts the program at exit 134; the
example under `examples/calculator/` asks before each step since that repair whether the result
would pass either end, and fails `does_not_fit` naming the step, in both of its forms. The code
below keeps the older shape for the same reason as the flag above.

```
## Calculator
#
# **Lexer**, **parser** and **evaluator** for arithmetic expressions
# with variables. A compiler in miniature.
#
# Grammar, increasing precedence:
#
#     expression := term ('+' term)*
#     term       := factor ('*' factor)*
#     factor     := number | name | '(' expression ')'

## Generic library

# Applies `f` to every element, in order. Named `apply` rather than `map`
# because `map` is a built-in name and no file may redeclare one (panel 015);
# the point here is generics, and any name demonstrates them.
function apply<A, B>(xs: [A], f: (function(A) -> B)) -> [B]
    out: [B] @ []
    for x in xs
        out @ out.push(f(x))
    return out

# Reduces the sequence to one value, from the left. `fold` is a built-in name
# too, so this one is `reduce`.
function reduce<A, B>(xs: [A], initial: B, f: (function(B, A) -> B)) -> B
    acc: B @ initial
    for x in xs
        acc @ f(acc, x)
    return acc

function plus(a: i64, b: i64) -> i64
    return a + b

test "generics work across types"
    assert [1, 2, 3].apply(double) == [2, 4, 6]
    assert [1, 2, 3, 4].reduce(0, plus) == 10

function double(n: i64) -> i64
    return n * 2

## Tokens

variant Token
    num
        v: i64
    name
        s: str
    plus
    times
    lparen
    rparen

# Text and position. Travels through the lexer as `@`.
record Lex
    text: str
    pos: i64

function at_end(l: Lex) -> bool
    return l.pos >= l.text.len()

function here(l: Lex) -> u8
    return l.text[l.pos]

function advance(@l: Lex)
    l.pos @ l.pos + 1

function is_digit(c: u8) -> bool
    return c >= '0' && c <= '9'

function is_letter(c: u8) -> bool
    return c >= 'a' && c <= 'z'

# Reads an integer, consuming it.
function read_number(@l: Lex) -> i64
    v: i64 @ 0
    while !l.at_end() && l.here().is_digit()
        v @ v * 10 + to_i64(l.here() - '0').must()
        advance(@l)
    return v

# Reads an identifier, consuming it.
function read_name(@l: Lex) -> str
    start = l.pos
    while !l.at_end() && l.here().is_letter()
        advance(@l)
    return l.text.slice(from: start, to: l.pos)

# Splits the text into tokens. Fails on the first unknown character.
function tokenize(text: str) -> [Token]?
    l: Lex @ Lex(text: text, pos: 0)
    out: [Token] @ []

    while !l.at_end()
        c = l.here()

        if c == ' '
            advance(@l)
        else if c.is_digit()
            out @ out.push(.num(v: read_number(@l)))
        else if c.is_letter()
            out @ out.push(.name(s: read_name(@l)))
        else if c == '+'
            out @ out.push(.plus)
            advance(@l)
        else if c == '*'
            out @ out.push(.times)
            advance(@l)
        else if c == '('
            out @ out.push(.lparen)
            advance(@l)
        else if c == ')'
            out @ out.push(.rparen)
            advance(@l)
        else
            return fail("unknown_char", "at position " + l.pos.to_str())

    return ok(out)

test "tokenizes numbers, names and symbols"
    ts = tokenize("12 + xy * (3)").must()
    assert ts.len() == 7
    assert ts[0] == .num(v: 12)
    assert ts[1] == .plus
    assert ts[2] == .name(s: "xy")

test "tokenize rejects the unknown"
    match tokenize("2 $ 3")
        .ok _  => assert false
        .err e => assert e.code == "unknown_char"

## Syntax tree

# A tree node. Children live in an array, which is the language's
# only indirection: that is what makes the recursive type finite.
variant Expr
    num
        v: i64
    variable
        name: str
    sum
        children: [Expr]
    product
        children: [Expr]

# Tokens and position. Travels through the parser as `@`.
record Parse
    ts: [Token]
    pos: i64

function parse_at_end(p: Parse) -> bool
    return p.pos >= p.ts.len()

function parse_here(p: Parse) -> Token
    return p.ts[p.pos]

function parse_advance(@p: Parse)
    p.pos @ p.pos + 1

## Parser
#
# Recursive descent. The four functions call each other; declaration
# order does not matter, so mutual recursion needs no forward
# declarations.

# A number, a name, or a parenthesised expression.
function factor(@p: Parse) -> Expr?
    if p.parse_at_end()
        return fail("unexpected_end", "the expression ends too soon")

    t = p.parse_here()
    parse_advance(@p)

    return match t
        .num n                   => ok(.num(v: n.v))
        .name x                  => ok(.variable(name: x.s))
        .lparen                  => group(@p)
        .plus | .times | .rparen => fail("expected_factor", "found an operator")

# An expression followed by its closing paren.
function group(@p: Parse) -> Expr?
    inner = expression(@p)?
    if p.parse_at_end()
        return fail("unclosed_paren", "missing closing paren")
    if p.parse_here() != .rparen
        return fail("unclosed_paren", "missing closing paren")
    parse_advance(@p)
    return ok(inner)

# A product of one or more factors.
function term(@p: Parse) -> Expr?
    first = factor(@p)?
    children: [Expr] @ [first]

    while !p.parse_at_end() && p.parse_here() == .times
        parse_advance(@p)
        children @ children.push(factor(@p)?)

    if children.len() == 1
        return ok(first)
    return ok(.product(children: children))

# A sum of one or more terms.
function expression(@p: Parse) -> Expr?
    first = term(@p)?
    children: [Expr] @ [first]

    while !p.parse_at_end() && p.parse_here() == .plus
        parse_advance(@p)
        children @ children.push(term(@p)?)

    if children.len() == 1
        return ok(first)
    return ok(.sum(children: children))

## Evaluator

# The value bound to a name, with a decent message if absent.
function lookup(env: {str: i64}, name: str) -> i64?
    if env[name].is_err()
        return fail("unknown_name", "undefined variable: " + name)
    return ok(env[name].must())

function sum_of(children: [Expr], env: {str: i64}) -> i64?
    tot: i64 @ 0
    for c in children
        tot @ tot + evaluate(c, env)?
    return ok(tot)

function product_of(children: [Expr], env: {str: i64}) -> i64?
    tot: i64 @ 1
    for c in children
        tot @ tot * evaluate(c, env)?
    return ok(tot)

# The value of the tree. Fails on the first unknown name.
function evaluate(e: Expr, env: {str: i64}) -> i64?
    return match e
        .num n      => ok(n.v)
        .variable x => env.lookup(x.name)
        .sum s      => s.children.sum_of(env)
        .product q  => q.children.product_of(env)

# Every name appearing in the tree, with repetitions.
function names_used(e: Expr) -> [str]
    return match e
        .num _      => []
        .variable x => [x.name]
        .sum s      => names_of(s.children)
        .product q  => names_of(q.children)

function names_of(children: [Expr]) -> [str]
    out: [str] @ []
    for c in children
        for n in c.names_used()
            out @ out.push(n)
    return out

## Interface

# From text to result, in one call.
function calculate(text: str, env: {str: i64}) -> i64?
    ts = tokenize(text)?
    p: Parse @ Parse(ts: ts, pos: 0)
    tree = expression(@p)?
    if !p.parse_at_end()
        return fail("trailing_tokens", "leftover input at the end")
    return evaluate(tree, env)

test "precedence and parens"
    empty: {str: i64} = {}
    assert calculate("2 + 3 * 4", empty).must() == 14
    assert calculate("(2 + 3) * 4", empty).must() == 20
    assert calculate("2 * 3 * 4", empty).must() == 24

test "variables from the environment"
    env = {"x": 10, "y": 4}
    assert calculate("x * y + 2", env).must() == 42

test "errors reach the top"
    empty: {str: i64} = {}
    match calculate("2 +", empty)
        .ok _  => assert false
        .err e => assert e.code == "unexpected_end"
    match calculate("z + 1", empty)
        .ok _  => assert false
        .err e => assert e.code == "unknown_name"
    match calculate("(2 + 3", empty)
        .ok _  => assert false
        .err e => assert e.code == "unclosed_paren"

test "values are always copies"
    a = [1, 2, 3]
    b: [i64] @ a
    b @ b.push(4)
    assert a.len() == 3
    assert b.len() == 4

## To do

# Simplify the tree: `x * 1` becomes `x`, `x + 0` becomes `x`.
function simplify(e: Expr) -> Expr
    ???

## Program

function main()
    env = {"x": 10, "y": 4}

    cases = [
        "2 + 3 * 4"
        "(2 + 3) * 4"
        "x * y + 2"
        "z + 1"
        "2 +"
    ]

    for c in cases
        match calculate(c, env)
            .ok v  => print(c, " = ", v)
            .err e => print(c, " -> ", e.code, ": ", e.msg)
```

---

## How to start

Suggested first move: **Part 10, step 1 and 2 only** — a lexer with rigid indentation and a parser
for a minimal subset (integers, `=`/`@` locals, `if`, `while cond`, `function` entities, arithmetic),
emitting nothing yet, with a `--dump-ast` flag and a handful of golden tests. Then show the author
the AST for a small program and let them predict the generated C before you emit it.

Do not build the whole language before running anything.

*Status note: this project is underway. The scaffolding, spikes, spec v0 and measurement baseline
exist (M-day-zero); this document is kept current with every decided amendment — history is in git, open
questions are marked inline as `OPEN QUESTION (panel NNN)`, and the session records live in
`docs/panel/`.*