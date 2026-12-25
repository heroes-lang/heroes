---
paths:
  - "compiler/**"
  - "runtime/**"
  - "tests/harness/**"
  - "examples/**"
---

# The shape of a file, and what a narrowing may rest on

Home of CLAUDE.md § 11's code conventions since 2026-09-07. What each rule cost
to learn is in `docs/records/contract/case-law.md`, cited as `CL-NNN`.

## Code is written to be read

Files stay short and single-concern. Every file opens with a module doc stating
its role and citing its design.md sections. Comments teach the invariant and the
why, never the diff. The author must be able to open any file and read it
without drowning (CL-001).

**The threshold is ~300 lines, in the unit `tests/harness/suite_layout.hero`
counts**, which is that instrument's own measure and not `wc -l`. Ask the
instrument, not the shell: by `wc -l`, 71 of 189 `.hero` files under `compiler/`
pass 300 while the suite is green, because the suite counts something narrower
and carries a per-file `DECIDED` table for the exceptions it has ratified
(measured 2026-09-07, CL-011).

Three things that threshold is not:

- **It binds the compiler's own code and not its tests.** A test file is read
  one case at a time and a case is self-contained (CL-011).
- **It is a number to think at, not a limit to round.** A file split against its
  own seam is harder to read than a long one, which is why one 400-line module
  was ratified where the cut ran through a shared cache key (CL-011).
- **It yielded entirely where the language forbade the seam.** Heroes refused
  module cycles, and a recursive-descent grammar is mutually recursive by
  construction, so its knots could not be split at all. A rule that cannot be
  obeyed is not a standard but a lie (CL-020). **Since panel 252's R1
  (2026-11-19) a ring of modules builds**, so the seam exists: the knots that
  stand, `grammar_expr.hero` and `ir/flatten.hero` among them, keep their rows
  on `suite_layout.hero`'s decided list and their maps until they are cut.

**What is owed in exchange, and it is what the threshold actually protects**: a
knot carries a module doc naming its cycle, its entry points, and which function
calls which, so a reader opens it and finds a map rather than drowning.

## A narrowing asks the value, never the world

A filter, an allow-list of kinds, or a `_ =>` arm is a decision, and its
correctness rests on something. Rest it on a fact about the value in hand, *this*
expression's extent or *this* declaration's fields, and never on a premise about
the world around it (CL-004).

**A fact about the value cannot expire. A premise about the world expires
silently**, and the comment justifying it goes on reading as correct, because the
argument stays valid and only the premise died. That is why a convention about
comment style catches neither.

Where a premise is unavoidable, two things are owed:

- write it as a **falsifiable claim**, not a justification;
- give it **a test that fires when it dies**, whose failure message names what
  depends on it. One premise, three dependants in three modules, one test.

And put the fallback in the **loud** direction: `_ => hero_unreachable()` beat
`_ => false` by a whole class of defect, and the same lesson was paid for twice
(CL-004).

## The top of the compiler's tree

Author's answers of 2026-11-13 and 2026-11-29 (M-compiler-layout), meant as:
*move the lexical layer into its own directory, split `pkgconfig_head` first,
and a rule and its check so the top stops growing back*. Until then nothing
decided which module may stand at the top of `compiler/`: M-selfhost-nesting
(2026-09-02) had nested the subsystems, and every module written since for the
lexer's or the checker's messages was born at the top, 129 of them on
2026-11-09 (`1517fae51`) and 138 on 2026-12-02 before the move (`90b6dfc02`).

**A module stands at the top for one of four reasons, and says which**, a row
of `TOP` in `tests/harness/layout_top.hero`:

- **`door`**, a phase's entry: `lexer`, `parse`, `resolve`, `checker`, `ir`,
  `emit`, `modules`, and `main` itself;
- **`foundation`**, used from three or more directories of the tree, which the
  check asks of the tree, so a foundation nobody shares any more is told;
- **`read`**, read by its path from outside the compiler, where a move breaks a
  reader the compiler cannot see (`foreign_words.hero`, which the site and the
  `spec` suite open);
- **`awaiting`**, a module of a phase whose directory is not made yet, the
  checker's messages and the parser's habits among them: a row a later move
  takes away, never one a new module may take.

**A new module is born in the directory of the phase it serves.** One that
belongs at the top takes its row in the same change, with its reason.

**The lexical layer, `compiler/lex/`, reads text and tokens and never the
parser**: no chain of `use` lines from a module of it reaches the parser's
cursor, its tree, its door or its directory (`PARSER` in the same file). It is
a chain and not a line because the one edge that made the layer the parser's
was indirect: `pkgconfig_head.hero`'s `use cursor`, through which the walk from
`lexer.hero` reached the parser whole. A reader of the parser's cursor stands
in `parse/`, under its budget.

The judge is the `layout` suite (`layout/top` and `layout/lex`); the write
hook asks the written file the same two questions (`.claude/hooks/ceiling.py`,
`top_verdict`), reading the tables from the judge's file, and since 2026-12-24
the commit guard asks them of every module a commit carries, a moved one among
them, in the tree the commit leaves (`.claude/hooks/carried_top.py`, defect
3425). Both tell a row a module left behind too, the write hook at the next
write of a module or of the tables, since a move by `git mv` runs none.
`PARSER` is a premise about the world, so a name in it the tree no
longer holds is red too: a refusal of a name nobody has watches nothing.
