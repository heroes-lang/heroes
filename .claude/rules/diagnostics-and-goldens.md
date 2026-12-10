---
paths:
  - "tests/golden/**"
  - "tests/harness/**"
  - "compiler/print/**"
  - "compiler/check/**"
  - "compiler/resolve/**"
  - "compiler/mutate/**"
---

# Diagnostics and goldens

Home of CLAUDE.md § 8 and § 9 since 2026-09-07. What each rule cost to learn is
in `docs/records/contract/case-law.md`, cited as `CL-NNN`.

## Errors are a deliverable

Every `Diagnostic` carries `Fix`es tagged `certain` or `guess`, and only
`certain` is machine-applicable. An error carries everything needed to fix the
mistake it names without opening another file (design.md §4.17; *the
program* until panel 187, ratified 2026-10-03, read the promise as per message).

**A `certain` fix repairs the defect the diagnostic names. A fix that leaves the
defect standing is a `guess`, however well it compiles** (`/decide` 2026-09-08,
on the compiler seat's finding at panel 118). design.md §4.17 answers the
inverse case only — a fix that *changes* meaning, "change save's signature to
accept a str id" — and panel 071 answers the same inverse. This is the case
where meaning is preserved **and so is the bug**: `.is_err()` on a discarded
fallible is behaviour-identical and keeps the swallow, so certifying it would
make `heroes check --apply` automate defeating the rule M-discard-refusal
landed. **Compiling is not the bar**: `_ = xs.push(4)` compiles at exit 0 and
loses the element, which is why panel 071 made that fix a `guess` whenever a
receiver is in hand.

The discipline is a writer's and a reviewer's, and that is stated rather than
dressed as an instrument: no check can decide "repairs the defect" in general,
and panel 118 already recorded a prediction whose instrument could not exist.
What IS mechanical is the weaker half below — CI applies the fix and the result
must compile. Read at all **23** sites that can ship a `certain` fix (measured
2026-09-08: 53 `Fix(` sites in `compiler/`, 22 unconditional, one conditional in
`grammar_expr.hero`, one forwarder in `lexer.hero`); none violates the rule, and
the two nearest the line obey it by construction — `value_errors.hero`'s
`discarded_value` de-certifies on a fallible and downgrades on a receiver, and
`resolve/errors.hero`'s rename-to-`_` fires for a loop variable and a match
payload and never for a binding.

**Falsified 2026-09-28, twice, at the site this paragraph called nearest the
line** (`discarded_value`, now in `compiler/discard_errors.hero`). Its
`certain` `_ = ` on `total = base` over `- fee` wrote a program that compiles
and prints 100 where the subtraction meant 93 (defect 120, panel 181's
critic), and the audit panel 181's landing made of the same site found its
insertion placed by the value's span, so `(5)` alone took `(_ = 5)`, which
does not parse. Both repaired in `d13ddf2d`: `_ = ` is a `guess` on a line that
begins with a value's first token, and it is inserted at the line's first
byte. The 23-site reading of 2026-09-08 was a reading, not a run; the
instrument that caught both was `check --apply` followed by `run` on the
shapes beside the site.

Golden convention: `x.hero` plus `x.expected`, plus `x.fixed` where a certain
fix exists, and CI asserts the applied fix compiles.

**Widened 2026-09-28, defect 129's lane, on the coordinator's finding that a
case with no `.fixed` was never judged**: the sentence above left no answer for
a case whose certain fixes are right while it keeps a diagnostic no certain fix
repairs, and 39 cases were that. Such a case carries `x.applied`, what
`check --apply` writes, pinned byte for byte, not checking clean, and unchanged
by a second `--apply`; and a case with neither file is left as it is by
`--apply`, which `tests/harness/suite_fixes.hero` asserts of every case.

## The goldens

`UPDATE_GOLDEN=1` **does not exist and is not implemented**, and it is
forbidden outright in `tests/golden/check/` and `tests/golden/ir/`. The
contract's hard stops carry this one.

The assistant writes all cases. Each milestone's five adversarial cases stay
marked `# UNVERIFIED — pending debrief` until the author reads them in
`/learn`; bulk regression cases are labelled as such. That marker keeps its
exact wording, because it is in 39 files (measured 2026-09-07) and a record is
not rewritten.

**Every diagnostic is annotated in the source that provokes it**, `#~ <code>`
for this line and `#~v <code>` for the next, *in addition to* the `.expected`
snapshot. That is rustc's rule and rustc's reason: the redundancy exists
because snapshots are auto-generated and absorb mistakes, and because the
annotation shows where the span points without opening a second file. It is
what turns the convention into an invariant: a regenerator can rewrite
`x.expected`, but it cannot invent an annotation in `x.hero`.

**The emitted C is blessed in its blessed form** (the author's decision of
2026-11-29, lane emitstamp): every file under `tests/emission/`, each
platform's `<stem>@<platform>.c` included, and every `.expected` of
`tests/golden/emit/`, holds every byte the compiler wrote but the two it writes
about itself, the stamp's release and the sources line's key, each a
placeholder, `{\version}` and `{\sources}`. The comparison renders them with
the release `--version` names and the key the emission writes, then compares
the whole file byte for byte; the blessing and the CI's hand-back write the
placeholders and never the values. The form's home is
`tests/harness/emission_template.hero`.

A **fixed defect gets a case named after it**, carrying symptom, cause and date
(Go's `test/fixedbugs`). Every **verifier check has a test that makes it fire**
(LLVM's `test/Verifier`). An invariant that must hold on every accepted program
is asserted over `heroes mutate`'s corpus rather than over cases somebody
thought of (`llvm-opt-fuzzer`'s `verifyModule`).

## A new surface form lands in every tool that reads the language

A form is not landed when the parser accepts it (CL-036). The tools that
re-write or re-print a program each hold their own copy of what the language
is, and one that has not learned the new form does not error, it **drops it**.
design.md §4.15 is what makes the formatter the worst of them: the canonical
form exists so that any textual difference between two versions is semantic, so
a formatter that quietly normalises a form away is the one instrument here whose
failure makes every diff untrustworthy. And the guard that watches the
formatter compares two **renderings**, so it can only see what the renderer
carries: it agreed with itself while the formatter deleted a word.

The list to walk, and each one is owed a test rather than a reading:

- **the formatter**, `compiler/print/fmt.hero`. Its test is a round trip,
  `format(parse(text)) == text`, for the new form and for the shape beside it.
- **every `--dump-<stage>` printer**, `compiler/print/dump.hero` and the IR and
  scope printers. One line of expected output each.
- **the formatter's own self-check**, which is the item the list's enforcement
  rests on: `compiler/cli/syntax_cmds.hero` hands it the exact pair the 2026-09-02
  defect produced and asserts it refuses.
- **`heroes mutate`**: a form it cannot re-print is a form it silently declines
  to mutate, so the rate flatters itself.
- **`heroes probe`'s independent reader**, `compiler/probe/reader.hero`, added
  2026-09-28 (panel 179): it counts only the tokens `fmt` can neither add nor
  drop, so a form `fmt` rewrites is one the reader must learn to leave out, or
  every variant of a file that holds it reads as a moved comment. Its test is
  a probe row: `heroes probe` over a fixture of the form at exit 0.
- **the diagnostics that quote a program back**, the `Fix` replacements above
  all, because a `certain` fix built from the wrong half of a new form is
  machine-applied into a program that does not parse.
- **`heroes measure`**, where the form has spec text.
- **the two things that COLOUR a program**, added 2026-09-10 by author
  instruction, and the only two entries on this list that live outside
  `compiler/`: `editors/vscode/syntaxes/heroes.tmLanguage.json` and
  `site/src/lib/highlight.ts`. They are on it for the reason the formatter is —
  each holds its own copy of what the language is, and one that has not learned
  the new form does not error, it **mis-colours**, which a reader trusts. The
  grammar's test is the `spec` suite's `colouring` checks; the site's, since
  2026-10-24, is its own build (`site/src/lib/lexed.ts`), which holds every
  program it colours to `heroes lex` token for token, with the suite's literal
  forms and every escape, and reads the grammar's literal rules rather than
  holding a third copy of them. **Since 2026-12-10 the same build holds the
  grammar and its theme, Heroes Night, to the site** (`site/src/lib/themed.ts`,
  the author's *1a*): the grammar run through VS Code's own tokenizer, every
  character's resolved colour compared with the site's, so a new form the
  grammar or the theme has not learned turns the site's build red, as one the
  site's highlighter has not learned does.

**And this clause was paid for before it was written.** Measured 2026-09-10, four
days after `f"…"` landed: the site's highlighter knew the form, read a string
with holes as `compiler/lex/lex_interp.hero` reads it, and cited that module by name;
the TextMate grammar had **no `f"…"` rule at all**, admitted **four escapes where
`spec:76` gives five** in a string — so a legal `\r` was painted
`invalid.illegal`, a correct program shown as an error — and knew **none** of the
six contextual marks `owned`, `tag`, `partial`, `link`, `package`, `as`. **The
asymmetry is the lesson**: one of the two kept up because somebody remembered,
and the list is what makes remembering unnecessary.

**What each is owed is a test and not a reading**, like every other entry, and the
seam already exists: `tests/harness/suite_spec.hero:49` reads
`spec/reserved-words.md`, so a check that compares each highlighter's word list
against `compiler/keywords.hero`'s 21 keywords and `compiler/inventory.hero`'s 39
built-ins has somewhere to live. **Nothing judged either file until then**
(`grep tmLanguage tests/harness/` was empty; `suite_records.hero` reads
`editors/vscode/icons` for the SVG-path rule alone), which is exactly how the
grammar rotted in silence.

## An instrument watches the world, never the program's current behaviour

Author instruction 2026-09-16, after three of them were found in one day
(CL-076). In their own words: *every time, the instrument was watching itself
instead of the world.*

**Before an assertion is written, name the fact about the WORLD it rests on.**
Then ask the one question that separates the two kinds: **what would still pass
if the thing under test were wrong?** An assertion nothing can falsify except
the instrument itself is watching the instrument.

Three tells, each cheap to check while writing:

- **it names an internal identifier** — a table id, an arena index, a symbol no
  author ever types — where the rule is about something somebody wrote. A
  closed `check`/`build` gap was guarded for a month by a unit test asserting
  `is_refusable` on an interned `.generic` type id; the compiler could have
  stopped refusing the program with every suite green.
- **its expected value was transcribed from a run** rather than derived from the
  contract, so it records what happened instead of what is owed. That is how a
  surface row came to demand `called from node_value` — the FALLBACK the runtime
  returns when the frame walk finds nothing — and to be green on the one
  platform that failed that way.
- **it compares for EQUALITY where the property is a predicate**: compiles,
  links, terminates, does not corrupt. `emission` blesses 240 emissions byte for
  byte, and 28 of them do not survive `-fsyntax-only`; three were shipping C
  that clang refuses, green.

**This does not weaken the snapshot rule above it.** A diagnostic is annotated in
its own source AND snapshotted precisely because the annotation is the second
witness this rule asks for: a regenerator can rewrite `x.expected` and cannot
invent an annotation. What is refused is a snapshot, or a unit assertion,
standing ALONE for a rule about programs.

**The repair when you find one is not to delete the instrument.** Add the witness
it lacks — the program beside the table assertion, the contract beside the
transcript, the predicate beside the bytes — because the old one still catches
the drift it was written for.
