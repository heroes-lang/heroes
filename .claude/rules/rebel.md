---
paths:
  - "rebel/library/**"
  - "rebel/examples/**"
  - "examples/**"
  - "compiler/**"
---

# Rebel, the compiler and the two groups of examples

Home of the two rules the author's decision 14 of 2026-11-15 put into the
contract (`docs/roadmap/milestones/M-rebel-library.md`, the author's decisions,
14 with 6 and 7). Rebel is a package a program takes or leaves, never the
language's (CLAUDE.md § 13, design.md §1.11); how it is made and how its code
is written is `rebel/examples/README.md`.

## The compiler does not use the library to write itself

`compiler/` takes nothing of Rebel: no `use <rebel>/…`, no catalogue, no copy
of a Rebel function under another name. What the compiler needs it writes
itself, in its own tree, and design.md §1.11 says why: the language must be
whole without a library, and the compiler is the program that proves it.
Decision 6 named the one exception it foresaw, **the package manager written
with Rebel**, on its own row of the chain, M-rebel-packages-manager, under
panel 242's ruler (design.md §1.11). **Withdrawn 2026-12-08 by the author's
decision**, meant as: *bringing Rebel into the compiler would spare us external
dependencies, but would break the no-standard-library promise for good*.
`heroes add` and `heroes fetch` are verbs of the compiler, so they take no
library either: feature 2315 is refused, and the row was retired into
M-delivered-toolchain (`docs/roadmap/scheduling.md`). Nothing under `compiler/`
reaches the library, with no exception.

**Amended 2026-12-10 by the author's *4c* on decision 3218** (panel 270's
reading, R3 amended), meant as: *`heroes add` asks the host for `gzip`,
inflating with Rebel's inflate brought into `compiler/fetch/` as the
compiler's own code, since the compiler is written with no library*. So one
copy stands: Rebel 0.1.0's reading side of DEFLATE and `gzip`, its `limit`
kept, is `compiler/fetch/inflate.hero` and `compiler/fetch/inflate/internal/`
since feature 3227 (2026-12-21), the compiler's own from then on, changed and
tested in its own tree, and reaching the library by no `use`. The sentence
above, *no copy of a Rebel function under another name*, holds for every
other function.

## The examples are two groups

- **`examples/`** holds the programs the compiler is tested on. They use no
  library, neither Rebel nor any other package, and stay a fairly complete set
  of what Heroes writes; a program there that needs a library's function
  carries its own, written from its contract.
- **`rebel/examples/`** holds the programs that use Rebel, each package's
  driver among them (`rebel/examples/README.md` § A2). Decision 7 gives Rebel
  a CI pipeline of its own, which compiles and tests Rebel and nothing else
  and starts only when a push touches it.

A program moves between the groups whole: one that takes Rebel leaves
`examples/` for `rebel/examples/`, and never takes it where it stands.
