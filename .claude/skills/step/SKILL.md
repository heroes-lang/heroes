---
name: step
description: Run one development step of the Heroes compiler autonomously — implement, test, queue what the author owes nobody (/learn) and what the compiler is waiting on (/decide), commit. Chains steps without stopping; use for every implementation step, including in unattended loops.
---

# /step [<milestone> <step>] — the development protocol

The assistant implements; the author's learning is real but **post-hoc**: it
happens in `/learn`, on the author's clock, fed by the queue this skill
writes. Never stop mid-step to ask the author anything. (Learn-first mode —
closed questions before implementing — only when the author explicitly asks
for it before a step; no other ceremony attaches to it.)

## 1. Orient
`git log --oneline -10` · the open decisions,
`heroes run tests/harness/issues.hero -- open --kind decision` · `ROADMAP.md` status · read
`spec/heroes-spec.md` in full. If no step was named, take the next one from
the ROADMAP.

**Opening a milestone means opening its own page, `docs/roadmap/milestones/<its name>.md`,
which carries its reasoning, and the open `feature` and `task` issues of its
GitHub milestone** (`heroes run tests/harness/issues.hero -- open --milestone <its name>`). That list is work with a home — a measurement to run, a
paragraph owed, a row to price — put aside precisely because doing it earlier
would do it against a smaller corpus or a compiler that had not grown into the
question yet. There is no `/scheduled` skill and there should not be one: a third
verb that reads a list `/step` already has to open answers no question the two
existing ones do not (CLAUDE.md §10's stopping rule, applied to the skills). What
the list needs is not a caller of its own, it is *this line* — without it the
file is write-only, which is the failure mode of every list nobody is obliged to
open.

**Every item is a GitHub issue, since 2026-10-12** (`.claude/rules/records.md`
§ The issues, the author's answers of that day). **An item the step finishes is
closed after the commit that finishes it**: `heroes run tests/harness/issues.hero -- close <number>
<closing.md>`, the closing text in a scratch file, which `close` appends under
`## The repair` for a defect and `## What was done` for every other kind, one
line or a few, ending with that commit's hash; that section is what the issue
says it delivered. **An item the step finds** is drafted in the lane's scratch
folder under `.claude/worktrees/`, never in a tracked path, read first as its
issue will stand with `heroes run tests/harness/issues.hero -- draft <draft.md>`,
and opened with `heroes run tests/harness/issues.hero -- file <draft.md>`, which
prints its URL; its kind is the one that
matches what it asks: a `feature` or `task` naming the milestone that owes it,
a `decision` if it names a default the compiler is running on, **a `defect` if
it is BROKEN** (a crash, a wrong answer at exit 0, a silence where a message is
owed; its number is the issue's, which `file` writes into its title); and a
question that only asks what is true is not an issue but a file of
`docs/learn/` (§ 4), and **never a bare bullet or a `## ` section**, which is a
notation no count in this project can see. Before the lists became issues a
ticked item had to be moved by hand, and by 2026-08-26 `DECIDE.md` held 138
ticked items and zero open ones: a rule nobody performs (CL-044, CL-080).

**The shape of a draft:** its card (`kind`, `area`, `milestone`, `filed`,
`commit`, `github`, eight lines and a blank one), then one line of three
fields, `- [ ] **<first field>** | <what, in one line> | <where to look>`, a
defect's ending ` · **class: <name>**`, then an optional body indented four
spaces opening with `**Origin:**` and its date, the same day as the card's
`filed`. The first field is what the instrument reads: `**M-<name>**` for a
milestone's work, `**panel NNN**` for a sitting's ratification, the title alone
for a new defect, the origin for a question. `file` refuses a draft that is not
in this shape and says why (`.claude/rules/records.md` § The issues).

## 2. Implement
- If the step touches a panel path (CLAUDE.md § 4), run `/panel` first, and
  asynchronously: adopt **the provisional resolution CLAUDE.md § 4 requires**,
  the most robust and complete one and never the cheapest, then queue the
  ratification. This line said *the conservative default* until 2026-09-07
  (`docs/records/contract/case-law.md` CL-040). **Ask once per milestone**, then convene
  without asking again.
- Write the code and the golden cases. Mark the milestone's 5 adversarial
  cases `# UNVERIFIED — pending debrief`; label bulk regression cases.
- **Format at the moment of writing**, `heroes fmt <file> --in-place`. Two of
  the four failures that stopped a full net on 2026-09-06 were a file written
  and not formatted, which costs nothing here and thirteen minutes there
  (`docs/records/contract/case-law.md` CL-063). A `PostToolUse` hook notices it too.
- Run the tests. **Since 2026-09-29 the gate for a repair or a step is the
  golden form that holds its cases and the compiler's own tests; the seed, the fixpoint and the full net run once per BATCH of at
  most five, in the lane that holds it** (CLAUDE.md § Verification;
  `.claude/rules/verification.md` § The batch; CL-079). What a hook can see on
  the touched file (parse, names and types, the line ceiling, a case's
  annotations) never waits for a suite. Until that day this bullet read: *the
  gate for a SUB-STEP is the named suites, one at a time, plus the compiler's
  own tests and the net's own tests; the full net runs once before a push and
  not at every commit* (CL-063), and the night before it changed, 8 gates of
  10 to 21 suites reported 0 failed for 0 defects closed.
  Naming a suite runs only that one, which is what makes a fast loop possible:
  `-- <compiler> records`. The three suites since **M-bootstrap-archive**
  (2026-08-19), with their counts in `ROADMAP.md` § Where we are and
  nowhere else:
  - `heroes test compiler/main.hero` — the compiler's own;
  - `heroes run tests/harness/main.hero -- <compiler>` — the net, which carries
    the double-emit determinism diff, the ASan `run/` goldens, the blessed
    emissions and the file ceiling inside it;
  - `heroes test tests/harness/main.hero` — **the net's own tests**, the one
    that goes red when an instrument's pinned number stops matching what the
    instrument reads.
  **And run the suite you did not expect to move, after the last edit rather
  than after the last interesting one** (CL-054): *my change cannot have touched
  that* is an inference, so it is either run or written down as a guess.

  **This line said "the two" until 2026-09-02 and the third one was red for six
  commits.** `ba8db62` re-baselined `suite_layout`'s ceiling table and left two
  asserts reading the old numbers — and that commit's own diff *states both new
  numbers in prose*, two screens above the asserts. `DESIGN-LOG` had already
  recorded the identical failure on 2026-08-31, *"a suite that had never been
  run"*, 83 of 90 while the other two were green, and recorded the lesson without
  giving it a caller. The command existed the whole time, in
  `docs/ROADMAP.md`'s verify block, which nothing obliges anybody to open. A rule
  written in one document and performed by nothing is CLAUDE.md §3's own story
  about `DECIDE.md`, and this is that story in the test suites.

  `cargo test` and `cargo clippy` were this line until the archive; the Rust they
  ran is the Rust bootstrap at `m-bootstrap-archive` and nothing builds it. Naming a suite runs only
  that one, which is what makes a fast loop possible: `-- <compiler> records`.

## 3. On failure
**A red batch gate is bisected, not re-run**: `git bisect` over the batch's
linear commits, the compiler rebuilt from `compiler/` at each step, the one red
suite; the culprit alone is redone (`.claude/rules/verification.md` § The
batch). Diagnose and fix autonomously. Record symptom → cause → fix in the milestone
journal, and queue the **raw symptom only** (golden diff, clang error, panic)
plus the fixing commit's hash — so the author can hypothesise in `/learn`
before reading the fix.

## 4. Queue comprehension — per new concept, not per step
When a step introduces a new concept (first tokens, first tree, first types,
first blocks, first C…), file 2–4 closed-form questions (a count, a choice
among structures, an output value) as questions of `docs/learn/`, one file each
in today's folder, `docs/learn/<year-month>/<day>/<stamp>-<slug>.md`, with no
card: `- [ ] **<origin>** | <question / task> | <where to look>`, the origin
naming the milestone it came from (`docs/learn/README.md`).
Plumbing steps — CLI, harness, refactors, bulk cases — add nothing.

## 5. Close
**A lane does not close a milestone.** One milestone, one file, one worktree is
the shape since 2026-09-12 (`.claude/rules/records.md` § Working in lanes); a
close re-measures the whole tree for § Where we are, and two lanes cannot both
be right about it. Closing is an act on the trunk, and closes accumulate into a
train.

Every step ends with a commit: `M-<name> step <k>: <what>`. The naming algorithm
for `<name>` is CLAUDE.md §14 — its only home.

Milestone close — the checklist (this is its only copy):
- goldens pass (ASan-clean where applicable); determinism diff empty (from M-scalars-run on);
- **the emissions of the cases this Mac skips, blessed on Linux arm64 before
  the push**, at every batch's close and every milestone's that moved the
  emitted C (author instruction 2026-10-11, after defects 558 and 604, the
  second the same omission a day later): `emission` whole in
  `heroes-linux-arm64:latest` with the round's compiler built in two stages
  from the seed (stage 2, the seed regenerated only where M-bounded-seed's
  rhythm asks, since 2026-10-17), the tree copied from `git ls-files`, read before, blessed
  with `UPDATE_EMISSION=1`, read after; only the files of the cases this Mac
  skips (`SKIP emission/...` in the Mac's gate) copied back, **and the
  container's own `<stem>@<platform>.c` of each program
  `platform_skips.platform_emissions()` lists** (author, 2026-11-28, defect
  2925: such a program is blessed on each platform, never one platform's bytes
  for all), a moved line of any other file being a platform divergence to file,
  not to bless;
- **the latency ceiling** (M-latency-ceiling, decision 2282), on the still
  machine and after the gate: `heroes run tests/harness/latency.hero -- record
  <stage 2> --note <milestone>` appends the latency ledger's row and prints the
  pins `tests/harness/suite_latency.hero` takes in the close's commit, the net
  red where the row passes the level; and `compare <the previous tag's
  compiler> <stage 2> --clock all`, the previous tag's compiler built in two
  stages from that tag's seed in a worktree of its own, where a loss counted
  past the floor of effect is paid before the tag, by a repair or by a decision
  naming its cause. The milestone's page asked for it at every close, the row
  scheduled by the author on 2026-10-14
  (`docs/roadmap/milestones/M-latency-ceiling.md`);
- journal `docs/records/journal/NNN-<slug>.md`, 3 sections: **goal** · **what
  surprised** (impersonal — shapes and rules, never scores) · **what broke
  and why**;
- one story beat, **a new file in `docs/records/book/beats/`** named
  `YYYY-MM-DD-HHMM-<slug>.md` and holding the one line
  `date | milestone | the beat`; the directory, read in name order, is the
  book's chronology, and no index of it is kept;
- one `decision` issue per decision made, drafted after the commit that
  applies it, its item ticked and its card's `commit` that commit, and opened
  with `file`, which closes it at once: the decision, its reason, its design.md
  § and its panel;
- **score every prediction whose milestone this is**, and lapse the ones you
  cannot: `grep -n "$(git describe --tags --abbrev=0)\|<this milestone>" docs/roadmap/milestones/
  docs/measurements/010-spec-budget-ledger.md docs/panel/*.md`. (It named
  `crates/heroes/src/measure/gate.rs` until 2026-08-23 — doubly dead: the tree is
  archived, and panel 086 moved the ledger's 38 rows out of that doc comment into
  the record above, where `tests/harness/suite_spec.hero` locks them to
  `SPEC_TOKENS`.) A prediction is scored, or
  it is marked `lapsed` in the ledger row that spent it and the clause it bought
  goes back to an open `decision` issue to be re-argued under the removal branch — **never
  renewed with a new milestone name** (panel 046 R2). This bullet exists because
  the mechanism failed without it: panel 036's *"Score at M-ffi-ladder close"*
  survived that milestone's close untouched;
- **re-check every open `feature` and `task` that two milestone tags have
  passed**, the one this close places counting: each filed before the newest
  tag already standing (`git tag --list 'm-*' --sort=-creatordate
  --format='%(creatordate:short) %(refname:short)'`), listed by `heroes run
  tests/harness/issues.hero -- open --kind feature` and `--kind task`, is run
  again against the tree and given a dated comment saying against which commit
  and what came out, then closed with the commit that settled it, closed with
  the reason it no longer applies, re-homed on a row still to come, or left on
  its row with that comment (issue 2092, M-rechecked-issues). A defect ages by
  rule, an `adjacent` one counting as `blocking` from its second tag, and a
  feature or a task did not: on 2026-10-14, 44 of the 49 open were filed in
  September against a tree that had since closed rows 33 to 65;
- **leave none of the milestone's own issues open** (author instruction
  2026-12-03, meant as: *I want to reach zero open issues at the end*;
  M-homed-issues, `docs/roadmap/scheduling.md`'s entry of that day): `heroes
  run tests/harness/issues.hero -- open --milestone <its name>` lists nothing
  when the tag is placed. An item the milestone did not do is moved to the
  row that owes it, by `edit` and a dated comment saying why it is that
  row's, or closed with its refusal written and the fact that would bring it
  back; never left where it is, and never moved to the next row because it is
  next. On 2026-12-03, 78 of the 103 open issues named
  M-rebel-packages-manager, the row then next, whose own work was one
  feature, 2315;
- **WRITE** the milestone's `/learn` offers as questions of `docs/learn/`
  (walkthrough, golden ratification, mutation drill, exit-quiz), and **do not
  put them to the author**. `/learn` is never convened by the assistant, not at
  a milestone close and not as a suggestion at the end of a step; this bullet
  and that rule used different verbs for the same act until 2026-09-07
  (`docs/records/contract/case-law.md` CL-044 is the neighbouring shape, and the rule is
  CLAUDE.md § 3);
- append the closing block — the status paragraph and the milestone's chain entry —
  to `docs/records/journal/NNN-<slug>.md` § *What landed, and what carried forward*, and
  leave `ROADMAP.md` § Where we are at **≤32 lines** (15 until 2026-09-12,
  when the section stood at exactly 15 and the next legitimate line would have
  gone red; `WHERE_CEILING` in `tests/harness/suite_records.hero` is the number
  and carries the reason). The ROADMAP says what is
  *next*; a closed milestone's record is its journal. (It reached 935 lines before
  this rule existed, growing ~66 per close, and the reader met 512 lines about the
  past before the first line about the future.)
- update `ROADMAP.md` § Where we are and § The chain — the closing row takes
  its date, tag and journal link, and the counts in the summary table are
  **re-measured, never carried** (CLAUDE.md §1). **The reasoning a future
  milestone has to honour stays in that milestone's own file under
  `docs/roadmap/milestones/`**, and the rest goes to the journal.

  **This bullet pointed at a § The milestones that does not exist, from
  2026-09-12 until 2026-09-14.** `72d5a623`, *"The ROADMAP becomes the chain and
  the status, and nothing else"*, deleted 301 lines and left the document with two
  sections; the line went on ordering a close to prune a third. **Four closes ran
  against it** — `m-reflection-verdict`, `m-declared-thresholds`,
  `m-deferral-ledger`, `m-handle-verdict`, each measured by ancestry rather than by
  date — and not one noticed, because an instruction naming a heading nobody can
  find reads as done. It is the shape CLAUDE.md § RUN IT warns about, in the one
  document that tells a session how to check its own work.

  **And the `**OPEN**` half is narrowed rather than deleted**: it said *the next
  row becomes `**OPEN**`*, which was true while `site/src/lib/chain.ts` asserted
  exactly one open row. It stopped asserting that on the author's decision of
  2026-09-12, because work happens in lanes and two sessions can hold two
  milestones. So the next row becomes `**OPEN**` **when somebody opens it**, and a
  close that opens nothing leaves it `scheduled` — which is what M-handle-verdict's
  close did, and why.
- **tag `m-<name>` LOCALLY, and stop there.** This bullet said *push
  `--follow-tags`* until 2026-09-07, and that command pushes the branch as well
  as its tags: the site lives on this branch and
  `.github/workflows/deploy-site.yml` publishes it on any push touching a path
  its `paths:` names, every file the site's build reads, the ROADMAP a close
  writes among them since 2026-10-24, so a close that followed this checklist
  to the letter published the site without asking. The push is asked for, with how many site
  commits would travel, and it carries the tag when the author says yes
  (CLAUDE.md § Hard stops, `docs/records/contract/case-law.md` CL-042).
  **That push is judged with the tag placed**: the guard in front of a push
  that can carry an `m-*` tag asks `records/tagged` and refuses on anything but
  a pass (`.claude/hooks/tagged.py`, defect 2198). A refusal is answered by
  `git tag -d m-<name>`, the list repaired or a waiver decided by the author,
  and the tag placed again; a local tag moves, a pushed one does not. Until
  2026-10-25 the close asked `records` before placing the tag, when `tagged`
  still judged the tag before it, and `m-thesis-harness` stood over two
  defects its own placing aged;
- site build log: only when the author asks (`site/README.md`).
- **the worktrees the milestone left, removed once the push and the tag stand**
  (author instruction 2026-11-09, meant as: *plan a way to clean the worktrees
  no longer used and already merged*). `.claude/rules/records.md` § Working in
  lanes already asked a lane removed *in the same session*, and on the evening
  this bullet was written 18 worktrees stood under `.claude/worktrees/` that
  every one of them had left behind, two of rounds at 5 GB each. Each worktree
  is measured, never recalled, by three tests run just before it goes: its
  HEAD is an ancestor of `origin/main` (`git merge-base --is-ancestor`); it
  holds no modified tracked file (`git status --porcelain
  --untracked-files=no` empty); and every untracked file is either already
  committed byte for byte (`diff -r` against the tree that holds it) or a
  binary the seed rebuilds. One that passes all three goes by `git worktree
  remove` (`--force` only past those untracked files) and its branch by `git
  branch -d`, which refuses a branch that is not merged; one that fails any
  test is listed with what failed and its removal is asked. A worktree a
  session still uses, a lane open or a sitting's seat before its synthesis,
  stays; the scratch folders follow the work that reads them, asked.
