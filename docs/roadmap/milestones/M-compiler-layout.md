# M-compiler-layout — the compiler's tree read from its directories, and its name

What a later milestone has to honour is here, and nothing else; the story will
be its journal.

**The question, the author's, 2026-11-09**, meant as: *what would it mean to
put more of `selfhost/`'s modules into directories; what would it cost, how
much cleaner would reading it be, how much better in general?* On that day the
top of `selfhost/` held 129 modules (`1517fae51`), 135 by the morning of the
answers (`ae969c89e`, 2026-11-13), and nothing decided which may stand there:
M-selfhost-nesting (row 29, 2026-09-02) had nested the subsystems, and every
module written since for the lexer's or the checker's messages had been born at
the top. **The answers**, 2026-11-13: the move of the lexical layer, with its
issue; `pkgconfig_head` split first; a rule and its check, so the top stops
growing back; the rehearsal at once. **And 2026-11-29**: `selfhost/` renamed
`compiler/` after `lex/`, in a window with no lane open; its own milestone; no
line budget for `lex/` for now.

**The lexical layer is what `lexer.hero` reaches**, the phase's door
(`lexer`, `parse`, `resolve`, `checker`, `ir`, `emit`, `modules`, `main`) and
the foundations (a module of the top used from three or more directories under
it, 22 on 2026-12-02) left out. Measured on `90b6dfc02`, 2026-12-02: 951
modules, 138 at the top, 7,807 `use` lines; the layer 60 modules, of which 59
move, since `foreign_words.hero` is read by path from outside the compiler (the
site's `tables.ts` and the `spec` suite); 229 `use` lines to rewrite in 78
files, 228 in 77 once step 1 had taken `parse/members_below.hero`'s
`use pkgconfig_head` away, the top left with 79. **One edge made the layer the parser's**:
`pkgconfig_head.hero` uses `cursor`, so from `lexer` the walk reached the
parser whole; with that edge cut it reaches no `cursor`, and the split is what
cuts it. Since panel 252's R1 (2026-11-19) a ring of modules builds, so the
split breaks no cycle: it separates two layers, the one that reads text and
tokens and the one that reads the parser's cursor, which is what
`suite_layout.hero`'s `BUDGETS` row for `parse/` says stays in `parse/`.

**Why the rename costs no `use` line.** A `use` starts at the directory of the
file compiled (spec § 1), and the key of a program's sources names a module as
its `use` line spells it and the root by its stem
(`compiler/emit/provenance.hero`), so the directory's own name reaches no line
of the compiler's code and no C name. Its price is outside: 1,437 lines in
497 living files on `251df5d6f` (2026-11-29; the harness, the hooks, the rules,
the workflows, `docs/learn`, the site), the seed regenerated, and every open lane, which adds
files under `selfhost/` and would meet the rename at its merge. The dated
records are not rewritten; they read `selfhost/` against the last commit that
holds it. **Why the name**: `selfhost` says how the compiler was born, the port
from Rust of 2026-08-17, and Rust has not been in the tree since
`m-bootstrap-archive` (2026-10-18); `compiler/` says what it is, beside
`runtime/`, `seed/`, `spec/` and `rebel/`, as Nim and rustc keep theirs
(`docs/measurements/008-compiler-sizes.md`). Milestone ids keep `selfhost`:
an id is never renamed.

**What the rename leaves, 2026-12-03.** Step 5 renamed the directory in one
commit, `a84c1cd84`, and three things keep the old name on purpose. The dated
records read `selfhost/` against `3b2a6a916`, the last commit that holds it
(`.claude/rules/records.md` § A tree of entries), and `MOVED` in
`tests/harness/suite_records.hero` follows `selfhost -> compiler` wherever a
record's path still stands. Two of the compiler's own tests,
`compiler/mutate/sha1.hero` and `compiler/mutate/mutant.hero`, hash the first
mutant of the recovery plan as it was frozen at `5a358eadd` on 2026-10-07,
whose key, `6a20fd3239cb781e`, is that of the `selfhost/` spelling, so the
literal is the record's and keeps it. And the hooks, which run from the main
checkout over every tree a session touches, ask each tree which of `compiler/`
and `selfhost/` it holds (`trees.compiler_dir`, step 5a), so a lane opened
before the rename is judged by the hooks after it; whether the second name can
leave `COMPILER_DIRS` is a question for the first close after the last such
lane is gone, not a premise. Left for later rows: the 48 rows of `TOP` marked
as awaiting their phase's directory, the checker's first among them, each a
move like step 2's with its own measurement.
