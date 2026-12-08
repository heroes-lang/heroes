# Who scheduled what, and what ratified it

Every scheduling note, ratification and author decision that a chain row would
otherwise carry inside a cell, keyed **by name** so a reorder moves a number and
never a name (CLAUDE.md §14). It left `docs/ROADMAP.md` on 2026-09-12, by author
instruction, because at 334 lines it was three times the table it annotated.

Every sentence here stood **inside a cell** until 2026-09-03, where it hid the
order the table exists to carry: the longest cell measured **383 characters**
against the 91 the table's widest now runs to. They are keyed by **name**, not by
row number, because a reorder moves a number and never a name (CLAUDE.md §14).

- **M-argv-execution** — **panels 097 and 098, ratified 2026-08-30.** `sq()` is
  deleted with it, and the Windows leg of CI goes green.
- **M-package-layout** — **panels 099, 100 and 101, all three ratified the same
  day**, 2026-09-02.
- **M-selfhost-nesting** — **panel 102, ratified the same day.** What the
  milestone found was not in its own plan: the flat prefixes had been holding
  module names out of the namespace where values live, so the collisions that
  mattered were local-against-module — 0 flat and 23 nested.
- **M-corpus-coverage** — **scheduled by author instruction 2026-09-02**, and
  ordered after the nesting so that the new programs are written against the
  final layout.
- **M-documentation-site** — **taken out of chain order by author instruction
  2026-09-02**, in the same breath as the nesting and the corpus, because the
  feature it documents had just landed and the site was silent on it. It was
  planned at position 36, after M-vscode-extension. It stands at 31 because the
  table runs closed-then-scheduled since 2026-09-03; the five milestones it
  overtook keep their turn and their order among themselves. **What the table no
  longer records is the plan** — that a milestone moved is here, in a sentence,
  rather than in a row's position, which is what the author's *"I want the
  table clean"* decided.
- **M-isolated-threads** — **moved ahead of packages by author instruction,
  2026-08-25.**
- **M-held-bytes** — **§4.19's fourth case, and the reasoning a later milestone must honour is in three sentences.** A declaration-site mark for pointer retention cannot be made right, because the decision is the C function's own ARGUMENT (`sqlite3.h:4888`, `curl_easy_setopt`'s second) and the header types both spellings `const char *`; a later milestone that reaches for `kept` or `transient` on a parameter re-argues panel 124 against a measurement. The lease is a COPY and never a pin, and its release is WRITTEN and never inferred (panel 124 R3, R4): a pin aliases `.cstr()` under copy-on-write, and an inferred release is the escape analysis panel 122 refused and panel 124 priced at 1.44 MB against 81.9 MB. And the pointer lives in ONE cell (panel 125): a lease's name stands only as an argument of a call, nothing but `end_lease` writes its cell, and a runtime guard that dereferences to validate is undefined on a foreign pointer — so a later `Ty` case, a registry, or a magic word is a route already measured and refused, and the record says by how much. **What it did not close is named**: a lease C retains past the `end_lease` the program wrote, or launders through a C function that returns its argument, is undecidable, and its instrument is the Linux `--sanitize` leg.
- **M-cstr-lifetime** — **placed first and alone by author decision 2026-09-09**, chosen over the coordinator's recommended order of three milestones (the budget instrument, then the parser seam, then the interpolation implementation). Its ground is § Precedence: the defect is a silent wrong answer with memory corruption, robustness is rank 3, and a milestone is tagged only over a clean list — so nothing else can close while `docs/work/DEFECTS.md` holds 022.
- **M-interpolation-verdict** — **scheduled by author instruction 2026-09-02**, closed 2026-09-09 with the verdict and not the form. What a later milestone honours: the brace is active ONLY behind an `f`, because 211 literals in the compiler's own modules hold one and an ungated brace is a two-stage bootstrap; a hole admits ANY expression, because the narrow rule costs more tokens and refuses a `???` the spec promises anywhere; and the form is ONE AST node with the holes as children, never a payload on `.str_lit`, because 59 walks would otherwise treat it as a leaf.
- **M-interpolated-strings** — **opened and closed 2026-09-09** (panel 121 R10). What a later milestone honours: only `{{` is doubled, because a `}` in text mode is text, and a hole whose expression begins with `{` needs a space after the opener for Python's reason; the desugar is the lowering's and the printers re-print the literal verbatim; a hole's type is `to_str`'s set, refused with `to_str`'s words. The constraints it inherits, measured at the open: a new node touches **85 sites in 27 files** that enumerate `.str_lit`; `grammar_expr.hero` is at 1002 of 1002 and a helper module that calls `parse_expr` closes a `use` cycle (R5), so the parser's hook stays in the knot and the DECIDED number rises by exactly its lines with the reason written; `check/walk.hero` 1700 of 1700, `ir/flatten.hero` 1102 of 1110, `print/fmt.hero` 1136 of 1150 get one-line arms that call helper modules where a helper needs no call back into the knot. The two spec sentences R6 accepted land WITH the clause, and the clause is re-measured on today's spec first.
- **M-robustness-guards** — **opened by author instruction 2026-09-03**, ahead of
  M-isolated-threads, out of a `/decide` sitting that closed ten items at once:
  *"ratify everything … choose the most robust and complete solutions over the
  cheaper ones … favour consolidation and the better solutions, not the
  shortcuts … more history and less attention to the token … more robustness on
  every platform, do not silence errors"*. Its six steps are the six `SCHEDULED.md`
  items that name it; two of them are sittings (the FFI pointer verdict, full five
  seats; the stack guard, soundness lane). The `records/names` check found the id in
  a list before it had a row here, which is the order CLAUDE.md §14 wants.
- **M-corpus-depth** — **closed 2026-09-04.** Scheduled by author instruction 2026-09-03, *"think
  about whether to add further examples, some of them more complex too, to have
  a wider net; look at what other languages have done as well"*, from a
  plan measured and approved the same day. The author placed it after
  M-robustness-guards, which closed that afternoon, so it first stood at 34 behind
  the open M-isolated-threads. Its step 0 — the first `heroes mutate` score over
  the 35-program corpus since 2026-08-13, and the corpus leg timed alone — landed
  with the scheduling, so the "before" exists before the first program does.
  **Then step 0 found `heroes mutate` unable to read `examples/` at all**, refused
  since 2026-09-02 (measurement 014), and the author moved the milestone to 33
  and opened it the same evening — *"bring those two steps forward right now, before
  M-isolated-threads"*, with *"the gate on every branch + the full score on the
  tags"*
  for the CI question — so that the metric the thesis rests on is repaired
  before anything else is measured against it. **Two milestones are open at
  once**, in two sessions, and the table says so rather than hiding one.
- **M-core-packages** and **M-web-framework** — **scheduled by author instruction
  2026-09-03**, the same evening, out of a reasoning session
  (https://github.com/heroes-lang/heroes/issues/819, which carries what it measured): *"I would like
  to have every tool needed to build a web framework in the style of Rails or
  Django, or even thinner, like Go, Echo or FastAPI"*, and then, when a single
  toolkit was proposed, *"I picture several packages that combine, and then the
  web one that uses them all; the model is Go, as organisation"*. Placed after
  M-package-manager because `heroes fetch` is what makes a package a thing you
  distribute. **Reversed later the same evening** — the packages stand before the
  manager since the reorder, and the bullets below say why. **Two rows because they are two deliverables** (CLAUDE.md §14): the
  packages, and the framework that composes them. The level is Go's and Echo's —
  everything explicit — because the Rails and Django shape rests on Part 6's own
  rows, metaprogramming, dynamic dispatch and inheritance (`design.md:2382-2404`).
  **The sitting sits at the opening, not at the scheduling**, on
  M-interpolation-verdict's precedent, and the author added its sixth question the
  same night: conditional compilation — *"conditional compilation with the
  if macro that is not a macro, though, or another keyword"*.
- **The chain was re-read and reordered late on 2026-09-03, by author
  instruction** — *"let us do a big think about the roadmap and about the
  things in decide and scheduled too … let us judge whether there are steps we
  have not considered so far … then we reorder them all in a very logical order"* — out
  of a reasoning session (https://github.com/heroes-lang/heroes/issues/820). Three
  faults in the order were measured and each moved a row: the language's one
  scheduled ruling sat at row 41, behind the packages, the framework, QBE and
  both tools, so **51,788 lines of Heroes in 178 modules** — the size of the one
  body of that kind today, measured 2026-09-03 — would have been written
  before it; Part 7 item 1 — closures, *"v1.5, immediately after the first
  running program"*, and that program ran on 2026-08-04 — had no row at all while
  M-web-framework's entry planned its middleware around the absence; and
  M-package-manager stood ahead of M-core-packages while the packages' own step
  13 was `heroes fetch`. **Seven rows entered, every one put to the author with
  a recommendation and every one accepted, one against it.** The numbers in the
  bullets below are **the ones those rows had on 2026-09-03**; four rows entered
  on 2026-09-04 and moved every number after 34, which is why this section keys
  by name and why the table above is the only current answer to *where*.
- **M-closures-verdict, M-reflection-verdict and M-deferral-ledger** — rows 35,
  37 and 38, with **M-interpolation-verdict** moved from 41 to 36 beside them:
  every ruling on the language's shape sits before M-core-packages, because the
  packages and the framework are the largest body of Heroes that will ever be
  written against the spec after the compiler, and a form that lands after them
  is a form they were written without. The spec had **378** tokens of headroom
  that evening (`heroes measure`: 3718 of 4096).
- **M-core-packages before M-package-manager** — rows 39 and 40, reversing the
  same evening's earlier scheduling: one distributes what exists, the packages'
  step 13 was already `heroes fetch`, and question (ii) of their opening sitting
  decides where a package lives, which is what `fetch` has to know. The `fetch`
  step moves to M-package-manager together with the root-level driver.
- **M-doc-generator** — **accepted against the recommendation**:
  `heroes doc` is in the record once, as the promise in Part 6's literate-source
  row, and CLAUDE.md §10's stopping rule refused two ROADMAP-scheduled verbs
  before it (`docs/measurements/003` rider 3, `outline` and `explain`). It
  stands after M-web-framework so that its witness — the packages' own API —
  exists, and its entry names the rule as the first question of its opening.
- **M-panic-location** — the cheapest half of *"a strong runtime"*: a
  panic today prints `panic: <msg>` and aborts with no line and no function
  (`runtime/parts/panic.c`), while the emitted C already carries `#line`. Placed
  after the runtime leaves M-isolated-threads' hands; it depends on nothing else
  and may be taken the day the threads land.
- **M-thesis-harness** — Part 11's metrics 2 and 4 have never run, and
  the instrument is a Heroes program over the HTTP client M-core-packages
  delivers. **The author's decision the same night**: a small seed of tasks
  written by the author at its opening, the bulk still at M-guide-book as decided
  2026-08-24.
- **M-lsp-server takes the incremental frontend** — the `SCHEDULED.md` item that
  asked *which milestone does it* has its answer: a server that re-checks on every
  save cannot wait 8 s for `heroes check` on the compiler's own source.
- **M-qbe-backend after the tools** — moved behind them at the reorder: the proof that the IR is
  target-agnostic is worth most when the IR has stopped moving, and every ruling
  above it may move it. Its cells said *Part 7.14* and now say item 15: item 14
  has been declaration visibility since panel 033 (`design.md:2562`, `:2579`).
- **M-install-channels** — before the gate: a Homebrew tap, winget, a Nix
  flake and a Docker image, all building from the seed with the one clang line,
  because `heroes` without clang compiles nothing and a prebuilt binary alone
  would be a decoy; prepared and tested in private, published as the gate's
  outward act. `heroes --version` printed `heroes 0.0.1` that evening and the
  tags are milestone names, so a version scheme comes with it.
- **M-declared-freer, M-thread-stacks, M-discard-refusal and M-check-completeness**
  — **four rows entered together on 2026-09-04 by author instruction**, *"fix
  SCHEDULED too, so that every item is attached to a roadmap step that is still
  to be done; if you cannot find one, create it"*. The instruction is a rule about
  `docs/work/SCHEDULED.md (retired 2026-09-12)` and these rows are what it cost: of its **29** items,
  measured that day, **twelve had no home a reader could reach** — nine named a
  waiting condition instead of a milestone (*"the next panel that touches
  emission"*, *"trigger, not a milestone"*), two named **M-corpus-depth**, which
  had closed that morning, and one named **M-ffi-ladder**, closed 2026-08-12. A
  list that schedules work at a closed milestone is a list that schedules nothing,
  and §14's rule that an id is never reopened is what turns the last one into a
  name of its own.
  - **M-declared-freer** carries panel 109's ratified `owned <C function>` mark
    and the two file splits that come before it. The name is **not**
    `M-foreign-ownership` on §14's rule that an id may make no claim a later
    milestone can falsify: the `ptr owned` half is refused under a standing veto
    with measured return conditions, so the ownership area has to stay free for
    the milestone that may deliver it. What this one delivers is narrower and
    exact — the freer is named in the declaration.
  - **M-thread-stacks** carries panel 107's adopted per-thread guard **and** the
    Windows `-Wl,/STACK:67108864` divergence that hid defect 008, because they are
    one subject seen from two sides: what happens when a stack runs out, and how
    much stack there is. Plural on purpose — 107 refused a uniform number on six
    measurements, so a name in the singular would assert what the sitting refused.
    It sits behind M-isolated-threads because 107 named that milestone as the one
    that inherits the bounds.
  - **M-discard-refusal** had an alias row since 2026-09-03 and no chain row, which
    its own `SCHEDULED.md` item said in its first line. The author places it: here,
    with the language's other rulings, because the verdict is given (`/decide`
    answer `3a`) and what is left is a sitting on the spec sentence and the
    diagnostic class.
  - **M-check-completeness** is the only one of the four with **no warrant**, and
    the row says so. Principle 0 holds it — panel 082 R3 ruled the direction and
    measured that nothing on the closure list needs it — so what schedules it is
    that its two items had been parked on a `grep` since 2026-08-16 with no row to
    read them. The phrase is the record's own: *check accepts ⇒ build succeeds*,
    false today wherever a generic stands between the rule and the type.
- **M-online-compiler** — **scheduled by author instruction 2026-09-06**,
  placed immediately before the gate for M-install-channels' reason and not for
  its subject: everything here is built and tested in private, and the outward
  act is the gate's. **It reverses half of a recorded refusal, and the row says
  which half.** https://github.com/heroes-lang/heroes/issues/820 refused *a web playground* on 2026-09-03 —
  one of five candidates https://github.com/heroes-lang/heroes/issues/854 records as refused *so the
  candidate is not proposed again as new* — with the parenthesis *Part 2 and Part
  9: wasm breaks the FFI premise*. Both cited passages, `design.md:590` and
  `design.md:2869`, are about a **Heroes program** targeting the web, and the
  compiler is a different program: it reads text and writes diagnostics and C,
  and needs no C library on the visitor's behalf. The half that stands is the
  visitor's program, and it is the milestone's whole subject — measured the day
  the row entered, **20 of 56** programs under `examples/` declare an `extern`,
  so what a stranger may name is a decision before it is an engine.
- **M-generated-programs** — **scheduled by author instruction
  2026-09-06**, placed after M-panic-location by the author out of four options
  put with a recommendation: *"Consider adding a step to the roadmap, towards the
  end, called something like consolidation — you say when it makes sense, maybe
  after the packages. It should create as many valid Heroes programs as possible
  that nonetheless make the compiler crash: hunt for bugs, looking too at the bugs
  that were found in other similar languages and compilers. The difficult
  conditions are the interfacing with C and very deeply nested structures. Purely
  and simply with fuzzing."* Rows 49–57 each move down one, which is this
  section's own shape: the numbers in the bullets above are the ones those rows
  had when they were written. **The gap it fills was measured before the row was
  written, and it is the direction of every instrument here.** `heroes mutate` is
  the inverse one — its own module doc says it takes the corpus programs that
  check clean and makes *one plausible mistake per site*, counting how many the
  compiler catches — so everything this repository points at the compiler is
  pointed at **wrong** programs, and nothing has ever pointed a machine at it with
  right ones. Of the **fourteen** defect entries in `docs/work/DONE.md` (the
  record numbers them 001–015 and uses 014 twice, which is a fault of the record
  rather than of the count), every *found by* field names a person: writing a
  program (006, 007), a panel seat (004, 010, 013, both 014s, 015), the baseline
  net run before touching anything (002), a `fmt` sweep (003, 005), the Windows
  box (008), a program's first run (009), the post-M8a sweep (001). **Four of them
  are at the C boundary and one is depth**, which is why the author named those
  two conditions and not others: 010, 013 and both 014s are FFI, and 007 —
  `heroes check` at exit **139** with nothing on either stream — was a valid
  program nesting deeper than the compiler's own recursive descent. `compiler/`
  holds **63** points where the compiler declares a case impossible
  (`hero_unreachable`/`unreachable()`, `emit/structural.hero` alone 12), and
  defect 006 is one of them reached by a program `heroes check` had just accepted.
  **The author took the widest option on all four questions** — the name, the
  placing, five oracles rather than crashes alone, and the harness rather than a
  new verb — so §10's stopping rule is not touched and the tool convenes no
  sitting; what may convene one is a repair that reaches the language.

- **M-typed-inspection** — **scheduled by author instruction 2026-09-06**:
  *"I would like to add a step that implements a debugger for the Heroes language,
  a first thinking over all the possibilities, and then tell me as well where you
  want to put it in the roadmap."* Rows 49–58 each move down one; the numbers in
  the bullets above are the ones those rows had when they were written. Three
  choices were put with a recommendation and the author took all three: the id,
  the row, and opening the `assert` defect below in `docs/work/DEFECTS.md` rather
  than carrying it only as a witness into another sitting. **What a stopped
  program shows was measured before the row was written, and the surprise is that
  half of it already works.** On this Mac, 2026-09-06: a breakpoint set on a
  `.hero` line is hit and the source line is printed, `bt` names Heroes frames at
  `.hero:line`, and a local carries the author's own spelling behind an index
  (`h3_base = 7`). What is broken is four things. `p p` is
  `error: use of undeclared identifier 'p'`, because the C name is `h0_p` and
  lldb's expression parser is C++. A `[T]` and a `{K: V}` are an opaque
  `HeroArrayHeader *` and nothing of the contents. A `T?` prints **both** arms,
  including a garbage `err` half, under a hashed type name. And the frame is
  flooded, because §7 hoists every local to the prologue: **139** in one blessed
  emission (`tests/emission/run-adversarial-aggregate-overwrite.c`, 111 named and
  28 temporaries) against the **247** in `syn/expr.hero::compared` that
  M-qbe-backend's own item already carries. **Two findings placed the row rather
  than the symptom list.** The promise has no instrument: the golden this file
  cites at `:452` is `heroes-cli/tests/golden.rs:1012` in the Rust bootstrap at `m-bootstrap-archive`,
  nothing has built that tree since M-bootstrap-archive on 2026-08-19, and CI
  installs lldb on the Linux leg for a test it never runs. And design.md's own
  consolation is false — Part 2 (`design.md:594`) refuses typed inspection on the
  ground that *"printing rich values is still `print`'s job"*, while `print(p)` on
  a record is a **compile error** and `assert` shows its two sides only for what
  `print` can print, so `assert [1, 2] == [1, 3]` prints the expression and no
  sides at all, silently, against `spec:202`. **The cheap route was run and not
  argued**: thirty lines of lldb Python read `len` from the header, resolved the
  `elem` descriptor pointer to the symbol `hero_desc_str`, found the C type
  `HeroStr` and printed `"ada"` and `"grace"`, with no compiler change and no
  runtime change — and `nm` shows a user type links as `_h_desc_Room_desc`, so the
  descriptor's own symbol is the type name the runtime does not carry. **Placed
  after M-panic-location** because they are two halves of one sentence and this is
  the expensive half: a program that stops says *where*, then says *what it was
  holding*. **Placed before M-generated-programs** on that row's own argument, one
  order up — its programs are the only ones here that nobody wrote, so reading the
  source helps least exactly there. **Placed before M-vscode-extension**, whose
  Debugging bullet states as a ceiling the thing this row removes, and that bullet
  is amended in the same commit rather than left to expire in silence. **Placed
  after M-reflection-verdict**, because a `to_str` derived over a record's fields
  is that sitting's own question and this row must not take it. **No warrant**: the
  §1.1 argument is available and is not claimed, because the only instrument that
  could measure it is Part 11's metric 4, which has never run. **The row was
  re-checked on 2026-09-07 by author instruction** (*"re-evaluate now, after other
  people's commits"*) after ten commits from a peer session closed
  M-declared-freer, which is the rule about reading a scheduling fact immediately
  before writing it doing its job: rows 48 and 49 had not moved, one staleness this
  commit was going to repair had already been repaired by that session, and two of
  the numbers written above were re-run rather than carried.
- **M-cleanup-verdict, M-arm-platform, M-deployable-binary and
  M-compatibility-promise** — **four rows entered together on 2026-09-10 by
  author decision**, out of the session that asked whether the chain was missing
  steps for the language to be usable for **production code that is not mission
  critical**. What produced them is § What production-ready means, and **six of
  its ten rows turned out to be owned already**. All four were put with a
  recommendation and all four accepted; each row's section carries its own
  measurements. **Two positions were choices rather than consequences and both
  are recorded**: M-arm-platform stands before
  M-core-packages, the robust position, where the cheaper one was before
  M-install-channels at the price of every package binding owing a
  re-measurement (CL-040); and M-compatibility-promise stands before the gate
  rather than inside it, because the gate is a checklist of outward acts and this
  is a suite. **What entered no row is recorded too**, in `docs/work/DONE.md`,
  because a candidate met by a rule must not come back as new.
- **M-core-packages' step order was reversed at the top on 2026-09-10 by author
  decision**, in the same session and from a different question: the author asked
  for a step before M-web-framework delivering mini packages, JSON and a small
  HTTP server in Go's shape, and **that step was already this one, already
  there**. What the question exposed, and what it cost, is in that milestone's own
  section; the author's question about how thick a wrapper over C should be became
  its opening sitting's question (ix) rather than a decision taken here.
- **M-microcontroller-verdict** — **entered 2026-09-10 by author decision**, out
  of the session that asked whether supporting a microcontroller such as the
  ESP32, or a program under an RTOS, would be worth a step, given a compiled
  language with no garbage collector. Three recommendations were put and all
  three accepted: a row now rather than a note, a verdict rather than a target,
  and the RISC-V chips first. The record was silent on the question, measured,
  so the row was written on what the compiler and the runtime answered on this
  Mac: its section carries the findings and
  `docs/measurements/026-the-two-facts-a-32-bit-target-refuses.md` the commands.
  The conservative route, a note and no row, was on the table and declined
  (CL-040). No board exists yet; the author is ordering one.
- **M-rotated-records** — **entered 2026-09-12 by author decision**, out of the
  session that asked whether more than one step could be taken at a time, with
  worktrees or otherwise. **The conflict was measured rather than assumed**: of
  the 100 most recent commits, `DESIGN-LOG.md` is touched by **40**,
  `docs/ROADMAP.md` by **31**, `docs/work/DONE.md` by **26** and
  `docs/work/DECIDE.md` by **24** — so two sessions meet in the registers and
  never in the compiler, and the answer is a shape rather than a git workflow.
  The author asked for the historical entries to move as well as the new ones,
  and what makes that safe was measured too: the 161 line-number citations into
  the two large records resolve to **54 distinct lines**, and the 43 in
  `DESIGN-LOG.md` every one of them open an entry — so a map with the same
  geometry keeps all 161 true, and makes them checkable for the first time,
  which CL-037 says no instrument can do today. **The row stands at the end of
  the table and is taken out of chain order**, next after the milestone now
  open: putting it in position would have moved twenty-three row numbers while a
  parallel session was committing into this same checkout, and the fifth
  renumbering (2026-09-08) is the reason that is worth avoiding.
- **M-handle-verdict** — **entered 2026-09-13 by author decision**, at panel
  135's ratification and on the assistant's recommendation, out of a defect the
  sitting found while measuring something else: `sqlite3_step(db)` for
  `sqlite3_step(statement)` builds at zero diagnostics and exits 139, because
  every C pointer that is not a `cstr` is one `ptr` (defect 029, reproduced from
  source before filing). **It delivers a decision and not a feature**, in
  M-closures-verdict's shape, which is why it is named for the ruling: the
  sitting may rule that nothing enters and the answer becomes a Part 8 wart or a
  Part 6 row with its falsifier. **Why it is not a step of M-deferral-ledger**,
  which it stands immediately behind: that milestone dates Part 7's items, and
  this question is on no list at all, so a row that inherited it would report a
  promise the record does not hold — the same reason M-cleanup-verdict is not
  one. **The row was put IN POSITION and moved twenty-two row numbers**, which
  the entry above this one names as the thing worth avoiding: the two conditions
  that made it avoidable then were a parallel session committing into this
  checkout and a position that carried no argument, and neither held here — the
  checkout was clean and held by one session, and the position IS the argument,
  since Part 7 item 5's own text keeps the distinct-types door open and panel 135
  deferred `alias` partly because a transparent alias catches none of this. The
  sequence was verified after the move rather than assumed: 77 rows, no gap,
  which is what `site/src/lib/chain.ts` asserts at build time. **A consequence
  recorded at the scheduling rather than found at the close**: `records/tagged`
  allows no tag over an open defect, so M-deferral-ledger closes untagged while
  029 stands, on M-anchored-spec's precedent, and its tag lands on the first
  commit where every list it leaves open is clean.
- **M-microcontroller-verdict, M-qbe-backend, M-journey-book and M-guide-book
  behind M-publication-gate** — **moved 2026-09-15 by author instruction**, four
  names and one word, *after*, in that order and with no reason attached, so
  none is written here. The rows they left, as the table numbered them that
  evening: 74, 70, 71 and 72; the rows they take: 75 to 78. The gate and the
  four rows that stood between come forward by the same count: M-deployable-binary
  from 73 to 70, M-install-channels from 75 to 71, M-online-compiler from 76 to
  72, M-compatibility-promise from 77 to 73, M-publication-gate from 78 to 74. A
  reorder and not an insert: the table stays 78 long, the closed block still ends
  at 57, and § The chain's own sentence about the boundary is untouched. **What
  it makes true**: the gate's outward act waits on no second backend, no ruling
  about a device and neither book. **What it makes false, with a dated
  correction under each sentence in its own file**: M-microcontroller-verdict's
  *before M-install-channels, which would otherwise ship for a class of machine
  nobody has ruled on*, since it now stands after the channels, the online
  compiler, the compatibility suite and the gate, first of the four; and the
  gate's *the site and both books will state the claim*, since at the gate only
  the site can and both books follow it. What still holds: M-qbe-backend after
  the tools and before the books, journey before guide, and M-thesis-harness
  ahead of M-guide-book, where the 2026-08-24 decision left the bulk of metric
  2's tasks. Verified after the move rather than assumed: 78 rows and no gap by
  a count over the table, and `site/src/lib/chain.ts`, which refuses a gap at
  build time, read the same table in a site build of 186 pages that completed.

**2026-10-04, M-issue-files opened at row 83, ahead of every scheduled row, by
author instruction.** The author asked, that evening, for every defect, decision
and closed record to have the structure of one GitHub issue, then for one
top-level folder holding them all (`.claude/rules/records.md` § The issues; the
decision is https://github.com/heroes-lang/heroes/issues/1654).
It is placed last in number and first in order because the lists it replaces are
where every other milestone's work is filed: a milestone opened before it would
file its items into a shape that was being retired. No row moved; § The chain
holds 83 rows with no gap.

**2026-10-12, M-typed-inspection opened at row 65, ahead of M-panic-location, and
the table re-ordered closed rows first, by the author's answers**
(https://github.com/heroes-lang/heroes/issues/2029). Asked whether the editor
extension's new debugging showed the variables and the stack, and told it did,
under the emitted C's names, the author took this row next, once M-issue-files
closed, over taking it at once or only its first two steps; its page had placed
it after M-panic-location as the expensive half of one sentence, and the order
is the author's now. And, meant as: *when you open the step, re-order the steps
with every closed one first; it does not matter if their numbers change*. So
rows 1–62 stand, M-inferred-cell (84, closed 2026-10-10) and M-issue-files (83,
closed 2026-10-12) take 63 and 64 in the order they closed, this row 65, and the
nineteen scheduled rows 66–84 in the order they stood; a record citing an old
number reads it at its date. § The chain holds 84 rows with no gap, by a count
over the table and by `site/src/lib/chain.ts`, which refuses a gap at build time.

**2026-10-14, M-buildable-structs opened at row 66, by the author's
instruction**, meant as: *when you have finished, start the next step*, given
once M-typed-inspection had closed on 2026-10-13. It is the first scheduled row,
so nothing overtook anything and no row moved; § The chain holds 84 rows with no
gap by a count over the table. Panels 178 and 194 sat on it; what their
landing already did, on 2026-10-06 and while the row stayed `scheduled`, is
the milestone's page.


**2026-10-14, the chain re-ordered consolidation first and six rows entered,
by the author's instruction**, meant as: *the next steps that consolidate the
language first, then the core and the other libraries, then the parallel and
extra things; and somewhere a step that re-checks every open issue so that the
fewest stay open*; then, the same afternoon, what the language lacks for the
author's end goal, promoting it, and a comparison with other languages. The
reading behind it: every scheduled row's page, the 65 open issues counted and
not yet run again, a measured rehearsal of a history rewrite (measurement
045), and three reviews of the plan. Each move, by name:

- **M-bounded-seed** enters at 67 and opens: the seed is 70% of the history and
  48% of its bytes are `#line` directives; its page has the numbers.
  *Corrected the same evening*: 87% of what a clone receives, not 70%, and
  301 versions where the page read 1,222 (measurement 045 § 7).
- **M-witnessed-seed** enters at 68: the fixpoint proves consistency and not
  provenance, and the Rust bootstrap at `m-bootstrap-archive` is the only second implementation
  the seed was ever compared with, so it leaves the tree only after that
  comparison is run again.
- **M-thesis-harness** moves from 73 to 69, ahead of the packages: the
  dependency its page states, M-core-packages' HTTP client, does not hold
  (`compiler/cli/refresh.hero` already reaches an HTTPS API through `curl`,
  and `examples/curl` binds libcurl); the site states the claim with no
  instrument behind it; and the author's held-out tasks are the slow part, so
  they start first.
- **M-rechecked-issues** enters at 70, in a lane beside the harness.
- **M-panic-location** and **M-generated-programs** keep 71 and 72.
- **M-compatibility-promise** moves from 79 to 73 and closes the consolidation
  block: its instrument exists already, the corpus at a release tag recompiled
  by today's compiler, and before the packages it is a ratchet on the largest
  body of Heroes after the compiler; it also carries the promise that the
  published history is not rewritten again.
- **M-latency-ceiling** enters at 74, before the packages.
- **M-core-packages, M-package-manager, M-web-framework and M-doc-generator**
  move from 67-70 to 75-78, in their own order.
- **M-compared-languages** enters at 79.
- **M-deployable-binary, M-install-channels and M-online-compiler** move from
  76-78 to 80-82.
- **M-lsp-server and M-vscode-extension** move from 74-75 to 83-84,
  immediately before the gate: the packages are written by the assistant
  through `heroes check --json`, so the server serves the people who arrive
  with the launch; its incremental frontend becomes M-latency-ceiling's return
  condition.
- **M-publication-gate** moves from 80 to 85; **M-launch-posts** enters at 86;
  the four rows the author put behind the gate on 2026-09-15 keep their order
  at 87-90.

**Considered and not entered, each with its rule.** `M-reach-manifest`, a
listing of what a program reaches through its `extern` groups: an inspection
with one caller, M-online-compiler's sitting, which keeps the question, and
CLAUDE.md § 6 refuses an effect system under any name. `M-separate-site`, the
site in a repository of its own: a pin between two repositories for 2% of the
tree, a second place where the truth lives; the question reopens at the gate.
`M-incremental-frontend`, a row for a frontend no ceiling yet asks for. No
sitting: a scheduling changes no language
(https://github.com/heroes-lang/heroes/issues/820). § The chain holds 90 rows
with no gap, by a count over the table and by `site/src/lib/chain.ts`, which
refuses a gap at build time.


**2026-10-18, M-readonly-lend entered at row 68, by panel 217's R6**, which
the author ratified on 2026-10-17
(https://github.com/heroes-lang/heroes/issues/2105), its one question answered
with the recommendation: the form, a new surface form whose walk through every
tool that reads the language is a milestone's work and not a closing step's,
lands on a row of its own, next in the chain. R6 owed the row at
M-buildable-structs' close, the sitting then unratified, and the author chose to
have it entered in the next session
(https://github.com/heroes-lang/heroes/issues/2132). It goes before
M-witnessed-seed because *next in the chain* is the sitting's word and that row
had not opened; the twenty-three scheduled rows after it each move one down,
their order kept. No new sitting: panel 217 sat on the form, and a scheduling
changes no language (https://github.com/heroes-lang/heroes/issues/820). § The
chain holds 91 rows with no gap, by a count over the table and by
`site/src/lib/chain.ts`, which refuses a gap at build time.

**2026-10-26, M-standalone-compiler entered at row 82, by the author's
instruction**, meant as: *search for a C compiler to embed in the Heroes
compiler, compatible with Windows, Mac and Linux, so that Heroes is a single
executable; then we evaluate it and work out what we must do*. The research
of that session is the row's page. The author's two answers the same day:
*everything, as Zig does*, for what must disappear from the machine, and the
row with a measured probe of clang embedded, for how to go on. It goes
immediately before M-install-channels because its delivery reverses that
row's premise, that a prebuilt binary is a decoy while `heroes` without clang
compiles nothing; the ten scheduled rows from M-install-channels on each move
one down, their order kept. No sitting: a scheduling changes no language
(https://github.com/heroes-lang/heroes/issues/820), and the row's opening
convenes one. § The chain holds 92 rows with no gap, by a count over the
table and by `site/src/lib/chain.ts`, which refuses a gap at build time.

**2026-11-06, M-package-manager opened beside M-core-packages, and
M-package-index entered at row 78, by the author's instructions** of that
day, given in conversation and meant as: *the dependency system is decided
before the core packages, and built twice, first over C, then over the core
packages, its interface unchanged*; and *one day there will be a Heroes
index, a site we download these packages from as well as from git, like `pip
install`, and the catalogue must allow for it now*. Row 77 opened on
2026-11-07 in the lane `pm-opening`, beside 76, which pauses after its first
batch until 77's first version can distribute it. The index goes immediately
after 77 because the catalogue 77 delivers must already name it as a source;
the fifteen scheduled rows from M-web-framework on each move one down, their
order kept. No sitting for the scheduling: a scheduling changes no language
(https://github.com/heroes-lang/heroes/issues/820); row 77's opening sitting
is 235, and row 78's opening convenes its own. § The chain holds 93 rows with
no gap, by a count over the table.

**2026-11-15, M-rebel-library opened, enclosing M-core-packages and
M-doc-generator, and M-rebel-packages-manager entered, by the author's
decisions 4 and 23**, given in the conversation that opened the milestone and
meant as: *a new row, at once, enclosing M-core-packages and M-doc-generator*
(decision 4, 2026-11-15), and *`web` for what Echo gives, which encloses
M-web-framework* (decision 23, 2026-11-16). The package manager written with
Rebel stays open on a row of its own, M-rebel-packages-manager, the one tool
that takes the library (decision 6), and feature 2315 moves to it; M-package-index
comes after it, as that row's page decided on 2026-11-17. The rows were written
into § The chain at the milestone's landing on 2026-11-19: M-rebel-library at
76, where M-core-packages stood, M-rebel-packages-manager at 78, M-package-index
one down at 79, M-core-packages, M-doc-generator and M-web-framework out of the
chain with their pages kept and their names retired in `names.md`, and the
thirteen scheduled rows from M-compared-languages on each one up, their order
kept. No sitting for the scheduling: a scheduling changes no language
(https://github.com/heroes-lang/heroes/issues/820). § The chain holds 92 rows
with no gap, by a count over the table.

**2026-11-19, what panel 253 left owed stays inside M-rebel-library, by the
author's answer** of about 21:25 to the coordinator's third question, meant as:
*no, I want to face them before closing this whole chat, so run them one at a
time and let us resolve them; and as always, when we close the steps no
blocking may be active*. So no row enters for R6's `fetch` placing a
`packages` list's closure, for R5's whole stack at an abort, or for R3's mixed
route of the system's cryptography on macOS: each is a step of M-rebel-library,
in that order (its page), and the row closes over zero open `blocking` and
`systemic` defects (CLAUDE.md § Verification).

**2026-11-29, M-compiler-layout entered at row 78, by the author's answers** to
the plan for the compiler's tree, given in conversation and meant as: *yes,
`compiler/` after `lex/`*, *its own milestone*, and *no line budget for `lex/`
for now*, after the answers of 2026-11-13 (*the move, with its issue*; *split
`pkgconfig_head` first*; *a rule and its check*; *the rehearsal at once*). It
goes at 78, before M-rebel-packages-manager, the row being worked in the lane
`lane-layout` while no other row was open; the fifteen scheduled rows from
M-rebel-packages-manager on each move one down, their order kept. Written into
§ The chain on 2026-12-03, in its lane, after the release coordinator's push 8
had written ROADMAP.md's status and with the coordinator's agreement that the
row, its page and its journal travel in the lane. No sitting for the
scheduling: a scheduling changes no language
(https://github.com/heroes-lang/heroes/issues/820), and the milestone changes
none either, a module's directory being no part of what a program means (spec
§ 1: a `use` starts at the directory of the file compiled). § The chain holds
93 rows with no gap, by a count over the table.

**2026-12-03, the scheduled rows re-ordered by the author's instruction**, given
in conversation and meant as: *let us reason about the roadmap ahead; something
is missing that triages all the open issues; look again at the other steps,
whether they make sense, whether they should be revised, merged or split; I
would take out the QBE backend, and the journey book because I have already
done it, and perhaps the LSP server with the VS Code extension, you think it
over, with a rough estimate of the complexity; and remember I want to reduce
the open issues, to reach zero at the end*. What was counted before anything
was proposed, on GitHub that afternoon: 103 issues open, 52 defects (2
`blocking`, 39 `adjacent`, 11 `improvement`), 38 tasks and 13 features, no
decision; 78 of the 103 named M-rebel-packages-manager, whose own work is one
feature, 2315; and M-rechecked-issues, row 71, had started from 57 open and
closed at 49, 42 of them left open with a dated comment. The coordinator's
proposal and the author's answers of the same hour:

- **M-homed-issues enters at 79 and opens there.** Every open issue is run
  again against the tree and left closed, repaired or on the row that owes it;
  every open defect is repaired; and a row's close leaves none of its own
  issues open (`/step`'s checklist). Batch 40, which the author opened the
  same afternoon over the 38 `adjacent` defects that placing
  `m-compiler-layout` would have aged into `blocking`, is its first repairs.
- **M-qbe-backend leaves the chain for good**, the author's answer *never* to
  the question whether taking it out meant not now. design.md Part 7 item 15
  calls it *scheduled, post-fixpoint*, and §1.11 rests *the IR stays clean and
  backend-agnostic* on that schedule, so both sentences go to a sitting
  (CLAUDE.md § 4) and the row's page is retired into none. Task 938 is that
  sitting's reading; feature 813, every local hoisted so that a recursive frame
  is sized by the whole body, is true whatever the backend and is given its
  outcome by M-homed-issues.
- **M-journey-book leaves the chain**, the author's word, meant as: *I have
  already done it, and I keep updating it as I go*. The book is the author's
  own, so no row owes it, and its page is retired into none. The beat each
  close writes (CLAUDE.md § 14) stays owed, by the author's answer: it is the
  book's material still.
- **M-lsp-server and M-vscode-extension are retired into M-served-editors**,
  which enters at 88, before the gate by the author's answer: the server has
  one client and is tested only through it, and two of the extension's four
  parts have landed (debugging through `lldb-dap`, a `.vsix` that installs).
- **M-published-packages enters at 82, split from M-package-index**, which
  keeps the index a package is fetched from. The author's order of 2026-11-17,
  the static half first and then the service that publishes, stands between
  the two rows, and the author kept the publishing before the gate, against
  the coordinator's proposal to put it behind.
- **M-promised-surface enters at 85, split from M-publication-gate**: issues
  2263 to 2267, 2269, 2303, 2637 and 2640 are work on what `1.0.0` promises,
  none of it an outward act, and the gate's page says its items get worse the
  longer they wait. The gate keeps 2268 and 1004, the channels' outward act
  and `v1.0.0`, and gains one condition: no issue of the project's own open.
- **M-standalone-compiler moves behind the gate, to 91**, by the author's
  answer, which turns their placing of 2026-10-26, *immediately before
  M-install-channels*. The channels are built from the seed with clang a
  dependency, as M-install-channels' page says they are today.
- **What keeps its place in the order**: M-rebel-packages-manager (80),
  M-package-index (81), M-compared-languages (83), M-deployable-binary (84),
  M-install-channels (86), M-online-compiler (87), M-publication-gate (89),
  M-launch-posts (90), M-microcontroller-verdict (92) and M-guide-book (93).
  Of the four rows the author put behind the gate on 2026-09-15, two have left
  the chain and two remain, M-standalone-compiler ahead of them.

The sizes the proposal carried are inferences from the dates of closed rows,
never measurements, and each new row's page says its own. No sitting for the
scheduling: a scheduling changes no language
(https://github.com/heroes-lang/heroes/issues/820); the sitting is for what
design.md says of the QBE backend. § The chain holds 93 rows with no gap, by a
count over the table: 78 `done`, one `**OPEN**` and 14 `scheduled`.

**2026-12-08, three rows fused into one and one retired, by the author's
instructions**, given in conversation while row 80, M-rebel-packages-manager,
was being planned. The coordinator had begun the measurement that row's page
asks, in a lane, and the author stopped it, meant as: *wait, the package
manager is a command of the compiler, so it cannot take Rebel, by rule*; and
then, meant as: *this is a higher-level decision; I need opinions, not big
measurements: bringing Rebel into the compiler would spare us external
dependencies, but would break the no-standard-library promise for good*. What
followed, in the same conversation:

- **Rebel never enters the compiler, the package manager included.** Feature
  2315 is refused and decision 6's one exception withdrawn
  (`.claude/rules/rebel.md`): `heroes add` and `heroes fetch` stay as
  M-package-manager delivered them, over C, `curl` and `git` run as programs.
- **No second binary.** The author's alternative, the package manager's
  commands taken out as Cargo stands beside rustc and managing Rebel's
  versions too, was weighed and left: CLAUDE.md § 10 refuses a second binary,
  a program's catalogue already pins every package it takes, Rebel among
  them, and `heroes` is a release tag built from its seed. Whether a package
  must also name the oldest `heroes` it builds with is unrun, and the opening
  sitting's.
- **M-standalone-compiler (91) retired into none**, meant as: *I have only one
  doubt about the standalone compiler, because those licence questions are
  paid at once; look quickly at what Go and the others did, whether they took
  these things in or not, and otherwise we move past that autonomy; we
  already took clang for granted when we took QBE out*; then, meant as:
  *retire it, like QBE*. Read on the web that day, each in the project's own
  documentation: Go's cgo asks for gcc or clang on the machine; Rust's
  `x86_64-pc-windows-msvc` target asks for the Visual Studio Build Tools and
  the Windows SDK, under Visual Studio's licence; Nim asks for a C compiler,
  which its Windows installer downloads as MinGW; of those read, Zig alone
  carries the headers and stubs of glibc, musl, mingw-w64 and macOS; Apple's
  SDK is not redistributable, read second-hand, and osxcross and xwin each
  download it on the user's machine. Unconfirmed that day: Go's own linker,
  V over TinyCC, Rust on Linux and macOS, and Microsoft's own terms. Task
  2232, that row's opening, closes with it.
- **M-rebel-packages-manager (80), M-package-index (81) and
  M-install-channels (86) fused into M-delivered-toolchain**, which enters at
  80 and opens there, meant as: *fuse rows 80, 81 and 91 into one single step
  at this point*; then, meant as: *and perhaps you must fuse in the
  installation channels too, like brew; but it is the one big step for this
  matter*; and, once row 91 had left, the three. Its first name,
  `M-standalone-toolchain`, left with row 91.
- **The opening sitting's first question**, meant as: *but I would still
  evaluate doing without git and curl, above all curl*. A question rather
  than a premise; the row's page carries it beside the index's engine, the
  channels' shape and design.md's sentences.
- **What keeps its order**: M-published-packages (81), M-compared-languages
  (82), M-deployable-binary (83), M-promised-surface (84), M-online-compiler
  (85), M-served-editors (86), M-publication-gate (87), M-launch-posts (88),
  M-microcontroller-verdict (89) and M-guide-book (90).

No sitting for the scheduling (https://github.com/heroes-lang/heroes/issues/820);
design.md's sentences on the exception go to the opening sitting. § The chain
holds 90 rows with no gap, by a count over the table: 78 `done`, two
`**OPEN**` and 10 `scheduled`.

**2026-12-08, later that day, row 81 merged into row 80, by the author's
instruction**, given in conversation while round 268's lanes ran, meant as:
*move this note before the table in the roadmap, and merge step 81 into 80*.
M-published-packages (81) retired into M-delivered-toolchain (80): publishing
to the index joins fetching from it, both answered by one index whose engine
the row's opening sitting rules, the one big step the author asked for that
morning. The id M-delivered-toolchain is kept: the row was opened that day and
its acceptance is written at its opening, so no promise of it changed shape
(CLAUDE.md § 14). What keeps its order, each one up: M-compared-languages (81),
M-deployable-binary (82), M-promised-surface (83), M-online-compiler (84),
M-served-editors (85), M-publication-gate (86), M-launch-posts (87),
M-microcontroller-verdict (88) and M-guide-book (89). The note naming the three
closed milestones with no tag of their own, which stood under the table, stands
above it, by the same instruction.

No sitting for the scheduling (https://github.com/heroes-lang/heroes/issues/820).
§ The chain holds 89 rows with no gap, by a count over the table: 78 `done`, two
`**OPEN**` and 9 `scheduled`.

**2026-12-08, that evening, two more fusions and the gate's first part, by
the author's answers**, given in conversation to the coordinator's questions,
the author having asked to see whether other rows could be fused to shorten
the chain; a reader's report read seven candidates against the pages and
recommended one. The answers, meant as: *merge M-deployable-binary into M-delivered-toolchain* (1a), *keep the gate and the first posts apart* (2a), *merge the online compiler and the served editors* (3b), and, of a cleaning the author asked for that evening, *the first part of M-publication-gate* (1b), *the living files alone, the records kept* (2a, the author turning a first 2b once a sitting's ruling on the records was recalled).

- **M-deployable-binary (82) retired into M-delivered-toolchain (80)**, the id
  kept: the row is open and its acceptance is written at its opening.
- **M-online-compiler (84) and M-served-editors (85) retired into
  M-reached-compiler**, a new id entering at 83, against the report's
  recommendation to keep them apart; its page records the reasons.
- **M-publication-gate (84) takes the tree made definitive as its first part**:
  every living file says only what is true at publication, the records kept
  (`.claude/rules/records.md` § A record is never rewritten).
- **What keeps its order**: M-compared-languages (81), M-promised-surface (82),
  M-reached-compiler (83), M-publication-gate (84), M-launch-posts (85),
  M-microcontroller-verdict (86) and M-guide-book (87).

No sitting for the scheduling (https://github.com/heroes-lang/heroes/issues/820).
§ The chain holds 87 rows with no gap, by a count over the table: 78 `done`, two
`**OPEN**` and 7 `scheduled`.

**2026-12-08, later that evening, two rows retired into none, by the author's
words**: of M-microcontroller-verdict, meant as *I doubt the microcontroller belongs in the roadmap; it is a possible future evolution; I would take it out now, otherwise I should put in every future platform*; and of
M-guide-book, meant as *I will write the guide book outside this repository, as the journey book; if it makes sense, take it out too*. The author had first asked to swap
M-launch-posts and M-guide-book; with the book gone the swap is moot.

- **M-microcontroller-verdict (86) retired into none**: a ruling on one future
  class of machine; its page keeps the seven questions, measurements 026 and
  027 stand, and task 1082 closes with it. The cheaper position the author
  declined on 2026-09-10, a note and no row, is the one taken.
- **M-guide-book (87) retired into none**, on M-journey-book's precedent of
  2026-12-03: the author writes the book outside this repository. Feature
  862 moves to M-homed-issues, a question of the language.
- **What keeps its order**: M-compared-languages (81), M-promised-surface (82),
  M-reached-compiler (83), M-publication-gate (84) and M-launch-posts (85).

No sitting for the scheduling (https://github.com/heroes-lang/heroes/issues/820).
§ The chain holds 85 rows with no gap, by a count over the table: 78 `done`, two
`**OPEN**` and 5 `scheduled`.

---

**What used to stand under the ROADMAP lives in `docs/roadmap/`** since
2026-09-12, by author instruction: the ROADMAP is the chain and the status, and
nothing else. `verify.md` is how to check the project from a cold checkout,
`production-ready.md` what that phrase means here and who owns each part,
`milestones/` one page per milestone with the reasoning its row cannot hold,
`shape.md` why the table looks the way it does and what it decided about
itself, this file who scheduled what, and `names.md` the map from every retired
identifier to the one in use. Each keeps its own title, so a citation repoints
by file rather than by searching.
