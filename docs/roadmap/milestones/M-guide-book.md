# M-guide-book — the guide


**Scheduled**, and it is the one milestone after the fixpoint that has a warrant.
The classic language guide, the K&R shape: read it front to back and you can
write Heroes; open it in the middle and you find the thing you were looking for.

- **Organised by subject, not by chronology**: values and types, bindings and
  `@`, control flow, records and variants, `T?` and failure, generics, the
  module, the FFI, the test blocks — each with the smallest program that shows it
  and one that gets it wrong on purpose.
- **It is not the spec, and it must never try to be.** `spec/heroes-spec.md` is
  the control instrument, budgeted at 4096 tokens precisely so that it can never
  become a teaching text; the guide is where the explanations, the worked
  examples and the "why it is like this" live, at whatever length clarity needs.
- **Its warrant is §1.1**: comprehension is this project's objective, measured
  rather than asserted, and a guide the author can read to rebuild the reasoning
  is that objective's final artifact.
- Where the guide and the spec disagree, **the spec wins and the guide has the
  bug** (CLAUDE.md §12) — and where the guide and the *compiler* disagree, that
  is a defect report on one of them, which is what the M-documentation-site check
  over `examples/` is for.
- **Metric 2's held-out tasks land here** (author decision 2026-08-24): they must
  be author-written or they measure the assistant's priors, and this is the one
  milestone whose own work *is* the author writing programs.

**Corrected 2026-10-14.** The site already holds a guide of fourteen chapters
in two languages (`site/src/html/docs/`), chapter for chapter the subjects
listed above, which is where this book starts. The specification's budget is
no longer 4096: it was 10240 on 2026-10-14.

**2026-12-07, feature 862 is this row's, and its opening owes a sitting**
(M-homed-issues step 6, its re-check against 7706806e5). A long signature has
no continuation: `heroes fmt` joins every signature onto one line whatever its
width, a comma after the last parameter is refused (`expected_parameter`), and
`heroes doc`, which entered after the feature was filed, prints a signature on
one line too. This is the row whose pages are 72 to 80 columns wide, the
reason the feature's origin gives (panel 110's historian). The route the
feature names, a trailing comma steering one parameter per line, needs the
grammar to take that comma first, so this row's opening convenes a sitting on
it (CLAUDE.md § 4); it is said here, not convened.

## Retired into none, 2026-12-08

**Retired 2026-12-08 into none**, by the author's words of that evening, meant as *I will write the guide book outside this repository, as the journey book; if it makes sense, take it out too*
(`docs/roadmap/scheduling.md`), on M-journey-book's precedent of 2026-12-03: a book the author writes
outside this repository is no row of its chain. Feature 862, a long signature with no continuation,
which the printed page made visible, is a question of the language rather than of the book, and moves
to M-homed-issues to be ruled there. Nothing above this line changes.
