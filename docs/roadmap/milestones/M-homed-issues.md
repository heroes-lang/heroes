# M-homed-issues — every open issue on the row that owes it, and no defect open

**Entered and opened 2026-12-03, at row 79, by the author's instruction**, given
in conversation and meant as: *something is missing that triages all the open
issues; and remember I want to reduce the open issues, to reach zero at the
end* (`docs/roadmap/scheduling.md`, the entry of that day). Scheduled, no
warrant. It is worked in the lane `lane-chain`, and its work stands on
GitHub as task 3049, filed the same evening, so whoever holds the row next
starts from there and not from a session's notes.

**What was counted before it was entered**, on GitHub on 2026-12-03, each line
its command's (`heroes run tests/harness/issues.hero -- open --json`, read at
18:29):

- **103 issues open**: 52 defects (2 `blocking`, 39 `adjacent`, 11
  `improvement`), 38 tasks and 13 features; no decision open.
- **78 of the 103 name M-rebel-packages-manager**, the row that was next: all
  52 defects, 19 tasks and 7 features. That row's own work is one of them,
  feature 2315. The other 25 name ten milestones: M-publication-gate 11,
  M-compared-languages 3, M-install-channels, M-qbe-backend and
  M-deployable-binary 2 each, and M-guide-book, M-package-index,
  M-microcontroller-verdict, M-launch-posts and M-standalone-compiler 1 each.
- **The earlier re-check did not reach zero, and was not asked to**:
  M-rechecked-issues, row 71, started from 57 open on 2026-10-25, closed 15
  and left 42 open with their dated comments
  (`docs/records/journal/070-rechecked-issues.md`), *left on its row with
  that comment* being one of the outcomes its close allowed.
- **The pace is there**: 705 issues closed between 2026-11-01 and the
  afternoon of 2026-12-03, by GitHub's search, 284 of them in the week of
  2026-11-23.
- **A sample of titles read for premises already false**: defect 2577 is about
  the `strconv` of the last version of `core`, the package that left the
  tree on 2026-11-19 (`7ddb4ed74`), and the tree tracks no file under
  `packages/` (`git ls-files`, 0); task 2313 is itself a search of every issue on
  dependencies and the core packages; task 2303 asks whether *the core
  packages'* names enter the `1.0.0` promise, and the library is Rebel since
  2026-11-15. A reading is not a measurement, which is why this row runs each
  one again.
- **19 of the 52 defects name a platform or a toolchain in their title**
  (Windows, GTK, x86-64, Rosetta, an old gcc, ppc64le), so their repairs are
  judged where that platform is (`.claude/rules/platforms.md`).

**Where the 52 defects stood as the row opened.** Defects 3047 and 3048, the
two `blocking`, are what `m-compiler-layout`'s tag waits on and are repaired
by that row's own session. **Batch 40 is this row's first repairs**: the
author opened it the same afternoon, in that session, over the 38 `adjacent`
defects that placing `m-compiler-layout` would age into `blocking`
(`.claude/rules/verification.md` § Bounded discovery; read from the rule,
`records/tagged` not run with the tag placed). Twelve are left for this row's
own batch: defect 3044, `adjacent`, filed 2026-12-03, and the eleven
`improvement`s, 2575, 2577, 2581, 2585, 2591, 2617, 2687, 2810, 2864, 2879 and
3019; and whatever batch 40 files beside its repairs.

**Batch 41 is this row's repair half** (the author's answer *1a* of
2026-12-03, given in the session that holds batch 40 and relayed to this lane
at about 21:05, meant as: *batch 41 takes every defect open when it is
composed*, defect 2865 once that session's panel 266 has ruled). So the twelve
above are not a batch of this row's own; they go into batch 41 with the rest.
Counted on GitHub on 2026-12-04 at 01:31 (`heroes run tests/harness/issues.hero
-- open --kind defect --json`): **67 open defects**, 3 `blocking`, 50
`adjacent` and 14 `improvement`, every one on M-rebel-packages-manager, 18 of
them filed since 2026-12-03 (3044, 3047, 3048, and 3050 to 3064). A batch holds
sixteen to sixty-four (`.claude/rules/verification.md` § The batch), so if more
than 64 stand open when batch 41 is composed, `/batch`'s order fills it and the
rest open batch 42; this row's acceptance, no defect open, waits on both.

**What it delivers.**

- **Every issue open at its start is run again against the tree** and carries
  a dated comment saying against which commit and what came out, then leaves
  in one of four ways: closed with the commit that settled it; closed with the
  reason it no longer applies, the reason a comment and never an edit;
  repaired here; or re-homed on the row that owes it. *Left where it is* is an
  outcome only where the row it names is the row that owes it.
- **Every open defect is repaired**, the `improvement`s too, or closed with
  the reason it no longer applies. The tag rule asks less, zero `blocking` and
  zero `systemic` (CLAUDE.md § Verification); this row's acceptance asks zero,
  the author's goal.
- **M-rebel-packages-manager stops holding what is not its own.** Of the 25
  features and tasks on it beside 2315, the runs owed on a native x86-64
  machine and on the Windows box are run (tasks 3012, 3013, 3015 and 3016),
  the questions that are decisions go to `/decide` (tasks 3009 and 3010,
  whose titles open *Decide*), the one that asks a sitting is given it (task
  3006), and each of the rest goes to the row that owes it or is closed with
  its reason.
- **The issues of the rows the re-ordering changed**: task 938 closes with the
  sitting on design.md's QBE sentences; feature 813, which named
  M-qbe-backend, is given its outcome; and issues 2263 to 2267, 2269, 2303,
  2637 and 2640 move from M-publication-gate to M-promised-surface.
- **A rule of the close**, so the pile does not grow back: a milestone closes
  over no open issue on its own GitHub milestone (`/step` § 5's checklist,
  the bullet of 2026-12-03). And M-publication-gate takes as a condition that
  no issue of the project's own stands open.

**What it does not deliver**: zero open issues. The features and tasks of the
rows still to come stay open on those rows, each closed or moved by its own
row's close; zero is M-publication-gate's condition, row 89.

**Acceptance.** `heroes run tests/harness/issues.hero -- open --kind defect`
prints nothing; `records/homes` and `records/tagged` are green with GitHub
asked; every issue open at the start carries its dated comment; no open
feature or task names a milestone that does not owe it, which for
M-rebel-packages-manager means the list `open --milestone
M-rebel-packages-manager` holds that row's own work and nothing else; and the
counts after stand beside the counts before in the journal, never in the
ROADMAP.

**Its size**, an inference from the dates of closed rows and never a
measurement: two to four days. Row 71 took one day over 57 issues with no
batch of repairs; this one reads 103, and its repairs are batch 41's (above;
until 2026-12-04 this sentence said *a batch of twelve after batch 40*).

**Named for the deliverable**, the issues each on the row that owes it,
`homed` being the record's own word (`records/homes`). The names refused and
why a new id rather than a reopening of M-rechecked-issues are
`docs/roadmap/names.md`'s.
