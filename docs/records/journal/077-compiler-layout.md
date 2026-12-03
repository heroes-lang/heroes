# 077 · M-compiler-layout: the lexical layer in its own directory, a rule and its check on what stands at the top, and the compiler's directory named for what it is

## Goal

On 2026-11-09 the author asked what it would mean to put more of the compiler's modules into
directories: what it would cost, how much cleaner reading it would be. M-selfhost-nesting (row 29,
2026-09-02) had nested the subsystems, and nothing since had decided which module may stand at the
top: every module written for the lexer's or the checker's messages had been born there, 129 on
that day (`1517fae51`) and 138 on 2026-12-02 (`90b6dfc02`). The author's answers of 2026-11-13:
the lexical layer moved, with its issue; `pkgconfig_head` split first; a rule and its check, so
the top stops growing back; the rehearsal at once. And of 2026-11-29: `selfhost/` renamed
`compiler/` after `lex/`, as a milestone of its own, with no line budget for `lex/` for now. The
reasoning a later milestone has to honour is the page,
`docs/roadmap/milestones/M-compiler-layout.md`.

The row was worked in one lane, `lane-layout`, on the night the release `v0.7.0` was being
gated, by the author's answer *b* relayed by the release's coordinator: the lane runs its steps
with narrowed judges, the seed with its fixpoint, and the compiler's and the net's own tests; the
release's gate runs the whole net, the site's build and the latency clocks over the merged tree.

## What surprised

**A rename that changes no line of code still moves the numbers pinned to text.** A `use` starts
at the directory of the file compiled (spec § 1), and the key of a program's sources names a
module as its `use` line spells it, so the compiler's own name reaches no line of its code, no C
name and no key. But `CLAUDE.md` names the directory in four lines and the registry of reserved
words in two, and `compiler` is not `selfhost` to a tokeniser, though both are eight letters:
the contract went from 8882 to 8878 on the reader's own and from 6729 to 6725 on the vendored
ranks, the registry from 1143 to 1141.

**A literal that looks like a path into the tree can be the key of a record.** Two of the
compiler's own tests hash `brace-same-line|selfhost/keywords.hero|S182` and compare it to
`6a20fd3239cb781e`, the first mutant of the recovery plan as it was frozen at `5a358eadd` on
2026-10-07. A rewrite of the tree's paths changed the text and not the key it must give. The
test's string is the record's, and keeps the name the directory had when the record was made.

**A check that runs from one checkout over another's tree must ask that tree what it holds.**
The hooks run from the main checkout over every tree a session touches, and four of them named
the compiler's directory by a constant. While the rename stood in the lane alone, the main
checkout's guard could not key the lane and refused its harness runs; once the rename reaches
the main checkout, the same constant would refuse every lane opened before it. Neither side of a
rename is the right constant: each tree answers for itself.

**A blind replacement is wrong exactly where a text speaks of the replacement.** The sentences
that said *`selfhost/` renamed `compiler/`* came out as *`compiler/` renamed `compiler/`*, two of
them, found by reading every rewritten line that had named both spellings before; and three
closed questions of `docs/learn/` were rewritten among 149, when a closed question is a record
from its first line.

## What broke and why

- **The compiler's own tests, 2 of 2412**, on the frozen plan's key above: the rewrite of living
  paths reached two test literals that cite a record. Repaired by keeping `selfhost/` in both,
  with a comment naming the plan's commit and day; the seed regenerated again over the repair,
  its fixpoint verified again.
- **The guard refused the lane's harness runs** (`cannot read .../lane-layout/selfhost/main.hero`),
  the provenance mirror keying the compiler at a constant path. Repaired on a branch of its own off
  `main`, `lane-hooks` (step 5a), to land before the rename: `trees.compiler_dir(tree)` answers
  from the tree, and the mirror, the write hook, the ceiling, the guard's messages and the Heroes
  twins take it from there.
- **Step 3's first draft recorded checks it had not asked.** A narrowed `layout` recorded a pass
  of `layout/top` and `layout/lex` on a module neither is about, which defect 209's and 215's
  tests caught by their counts; and it told nobody, at write time, of a foundation outside `lex/`
  that the layer uses taking `use cursor`, the very shape `pkgconfig_head.hero` had had. Both
  answered by asking through the module (`layout_top.reaching_through`, `lexical_reach`, the
  hook's `through_lexical`), each with a test that makes it fire.
- **A count written from memory**: the rule's first draft said 135 modules at the top on
  2026-11-09; the tree at `1517fae51` holds 129, and 135 is `ae969c89e`'s, 2026-11-13.

## What landed, and what carried forward

**What landed**, every item a commit of `lane-layout`: `900ddc6cb`, step 0, the id entered in
`names.md` and its two runners-up refused; `4dfdd019e`, step 1, `pkgconfig_head` reading no
cursor, its two readers moved beside their callers in `parse/`, whose budget rose by the 42 lines
that came home; `1e617e995`, step 2, the lexical layer, 59 modules, moved into `lex/`, 228 `use`
lines rewritten in 77 files, `lex` an area; `b1ca5a92b`, step 3, the rule of the top in
`.claude/rules/module-shape.md`, its 79 rows in `tests/harness/layout_top.hero`, judged by
`layout/top` and `layout/lex` and mirrored at write time by `ceiling.top_verdict`; `3b2a6a916`,
`origin/main` merged before the rename; `12a2bb184`, step 5a on `lane-hooks`, the hooks asking each
tree where its compiler is; `a84c1cd84`, step 5, `selfhost/` renamed `compiler/`, 951 files, the
living files rewritten and the dated records left to read against `3b2a6a916`, `MOVED` following
the old spelling, the seed regenerated in one stage from `3b2a6a916`'s with its fixpoint over two
generations; `09ce5bf18`, `lane-hooks` merged into the lane; and the commit carrying this
journal, the row, the page and the beat.

**Judged in the lane**: the seed's fixpoint over two generations by `cmp` (sources
`6a23323e753cc3f5`); the compiler's own tests, 2412, all passed; the net's own tests, 755, all
passed; the hooks' own tests, 283 on `lane-hooks` and 292 in the lane once it was merged, OK; the
Heroes twins' own, `guard_bash` 56, `trees` 12 and `tagged` 17, all passed. **Owed to the
release's gate**, by the agreement above: the whole net, the narrowed suites this session's hooks refused before `lane-hooks`
landed, the site's build, `rebel_index`, the latency ledger's row and the comparison against
the previous tag's compiler.

**Carried forward**: the GitHub label `area:lex` and the milestone `M-compiler-layout`, the
author's to create; the `decision` issue of the answers of 2026-11-13 and 2026-11-29, filed once
the commits stand on `origin/main`; the open issues that name `selfhost/` in their bodies, 53 on
2026-11-29, edited to the new name; the 48 rows of `TOP` awaiting their phase's directory, the
checker's first among them; and `compiler/fetch/index_source.hero`'s comment naming M-package-index
row 78, a row it left on 2026-11-19.
