# M-publication-gate — the last gate


The repository is **private** today and publishing is a hard stop that only the
author lifts (CLAUDE.md §14). This entry is the checklist that has to be true
first, and it exists because most of its items get worse the longer they wait.

**Overtaken in part on 2026-09-08 by `M-open-repository`** (author instruction;
this paragraph is written underneath rather than in place of the sentence above,
which was true when it was written). **The repository is public since
2026-09-08**, verified unauthenticated, and three of the bullets below were
banked by that milestone rather than by this one. **The licence re-check ran** and disagreed with what `NOTICE` said, which
is recorded there and in `vendor/tokenizers/README.md`. **The contribution
policy is in force**, and the finding is that neither half of it is a repository
setting: forking cannot be disabled on a public repository and pull requests
cannot be closed, so the policy is declared in `CONTRIBUTING.md` and a template
and `main` is protected instead. **The `main`-cannot-fail defect is measured**
rather than remembered, and it is in `docs/work/SCHEDULED.md (retired 2026-09-12)` with its three
exit codes.

**What this entry still owns is unchanged**: the thesis measured, the
compatibility paragraph and the `1.0.0` it governs, the trademark question, and
the outward act of the channels. Only `0.x`'s one sentence is published so far.
The gate is now the gate for *a finished thing being announced*, which was
always its subject, and no longer the gate for the source being readable.

**Already done, ahead of the milestone** (2026-08-11, because a repository
accumulates history and history cannot be relicensed retroactively): `LICENSE`
(Apache-2.0), `LICENSE-RUNTIME-EXCEPTION` — so a program compiled with Heroes
owes nothing for the runtime inside it — `NOTICE`, `README.md`, SPDX headers
across `runtime/`, and the attribution of the two vendored BPE tables.

**Still owed here:**

- **The thesis, measured.** Metric 2 has never run; §1.2's formula has two
  factors and only one is audited. The site and both books will state the claim,
  and stating it unmeasured publishes an opinion with a decimal point — the one
  thing §12 forbids, the author included. Not delegable: the held-out tasks must
  be author-written, or they measure the assistant's priors (panel 011).
  **Since 2026-09-15 both books follow the gate**, by author instruction, so at
  the gate it is the site alone that states the claim, and the books state it
  after.
- **A compatibility policy.** What v1 promises to somebody who writes code
  against it, in one honest paragraph. Silence reads as a promise.
- **The licence re-check on vendored material**, against the upstream
  repositories rather than against this project's recollection
  (`vendor/tokenizers/README.md` § Licensing).
- **The trademark question**, in the narrow form that actually applies: the name
  is a common word and does not worry anybody, but `site/`'s Aladdin Sane bolt is
  iconography attached to an actively managed estate. The style guide already
  keeps lyrics out; this is the other half, and it is cheaper to answer before
  publication than after.
- **Contribution policy in force** — the README's current answer ("issues yes,
  pull requests not yet") either stands or is replaced deliberately.
- **One defect that shows up on the second page of any tour**: `main` cannot
  fail, so a program that goes wrong still tells the shell it succeeded (queued
  from panel 030). Whatever M-ffi-ladder decides for `exit(code)`, this must not
  be true on the day the examples go up.
- **The outward act of M-install-channels**: the tap, the manifest, the flake and
  the image go where a stranger can reach them here and not before, and each is
  installed once more from its public address.
- **The version scheme is in force** — a number `heroes --version` prints and a
  formula can pin, with the compatibility paragraph above saying what it
  promises; `heroes 0.0.1` and milestone-named tags are what stood on 2026-09-03.
  **In force since 2026-09-07** (CLAUDE.md §14 § Release tags): `vX.Y.Z` tags,
  `v0.1.0` first, and what 0.x promises is one sentence. What this bullet still
  owes is `1.0.0`, which is the day the compatibility paragraph above is
  published and not before.
---

**Corrected 2026-10-14.** The compatibility paragraph this page owns is
delivered by M-compatibility-promise, now at row 73, and published here. *`main`
is protected* (M-open-repository's account above) is false on 2026-10-14:
GitHub's branch-protection API answers *Branch not protected*. *SPDX headers
across `runtime/`*: 24 of its 33 `.c` and `.h` files carry one. The first posts
follow this gate at row 86 (M-launch-posts), and the question of a repository
of the site's own reopens here.

**Corrected 2026-10-15**: the correction above is itself wrong. *`main` is
protected* was true. The repository ruleset *main is not rewritten*, active
since 2026-09-08, refuses a deletion and a non-fast-forward update of `main`,
and a second, *release and milestone tags are immovable*, refuses them for
every `v*`, `m-*` and `site-v*` tag. The branch-protection API that
correction read does not see rulesets; `gh api
repos/heroes-lang/heroes/rules/branches/main` lists them. Both were suspended
for the one rewrite of the history and put back the same (measurement 045
§ 8).

**Renumbered 2026-10-18**: M-readonly-lend entered the chain at row 68 by
panel 217's R6, so the two rows the correction of 2026-10-14 names moved one
down, M-compatibility-promise to 74 and M-launch-posts to 87.

**Renumbered 2026-10-26**: M-standalone-compiler entered the chain at row 82,
so this row is 87 and M-launch-posts 88; M-compatibility-promise stays at 74.

**Renumbered 2026-11-07**: M-package-index entered the chain at row 78,
so this row is 88 and M-launch-posts 89.

**2026-12-03, nine of this row's issues leave it for M-promised-surface**,
entered at row 85 by the chain's re-ordering of that day
(`docs/roadmap/scheduling.md`): issues 2263 to 2267, 2269, 2303, 2637 and
2640, work on what `1.0.0` promises, built and tested in private, which this
page's own first paragraph says gets worse the longer it waits. This row is
89, after M-served-editors, and keeps the outward act and what it rests on:
task 2268, the paragraph published in `README.md` and on the site; task 1004,
the trademark question; the channels made public; and `v1.0.0`. **It gains one
condition, the author's of that day**, meant as: *I want to reach zero open
issues at the end*. The gate is passed over no open issue of the project's
own, `heroes run tests/harness/issues.hero -- open` listing none: what is
meant for after the launch is written on the page of the row that owes it and
its issue closed with that page named, never left open across the gate.
M-launch-posts is row 90. Of the four rows the author put behind the gate on
2026-09-15, M-qbe-backend and M-journey-book left the chain this day and
M-microcontroller-verdict and M-guide-book remain, at 92 and 93, with
M-standalone-compiler ahead of them at 91.

**2026-12-08: the tree made definitive is this row's first part**, by the author's answers *1b* and
*2a* that evening (`docs/roadmap/scheduling.md`), meant as: *a step, or part of one, that cleans the
whole repository of obsolete things, comments no longer valid and useless redundancies, so that the
image of the repository I publish holds definitive things; the evidence stays in git's history*. Before
the gate is read, every living file (the code and its comments, CLAUDE.md and the rules, design.md, the
roadmap's pages, the README, the site) says only what is true at publication: a sentence that narrates
its own history, a rule superseded, a redundancy, each removed, the history left to git. **The records
are kept** (`.claude/rules/records.md` § A record is never rewritten): the author's first answer, *2b*,
compacted them too, and was turned to *2a* minutes later, once a sitting's ruling on the records was
recalled. Nothing above this line changes, and the row numbers above are those of their dates.
