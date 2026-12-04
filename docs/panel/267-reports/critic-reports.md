# Panel 267: completeness critic, second pass over the seats' reports (2026-12-04, 06:15 to 06:30)

Read whole: `267-briefs/00-shared.md` and the three seat briefs, my first pass
`critic-briefs.md`, `measured.txt`, `measured-rerun.txt`, and the reports
`compiler-engineer.md`, `spec-warden.md` and `historian.md`. No verdict here.

What I ran, and where. In the sitting's tree (`lane-p267` at `9f6359342`, `git
rev-parse HEAD`) I used `./heroes-base` (`sources 0b0f88160f2fa982`). For two
checks I used the compiler-engineer's binaries, run but never rebuilt:
`heroes-base` (`sources 76f409401d7507d7`, the tree's key), `heroes-e` and
`heroes-a3`. Python ran as `python3 -I -B`, so no bytecode was written into
either tree. My runs wrote only this file and the sitting's `build/` cache of
one `heroes test`. No GitHub write: `gh issue view` and `gh issue list` only.
Six web pages were re-read.

## A correction to my first pass, said first

`critic-briefs.md` says `grep -n -- '--only\|-o <\|command line'
spec/heroes-spec.md` "finds only line 403". **It is false.** Re-run at 06:15,
the grep exits 1 and prints nothing. The spec-warden is right, and line 403
holds none of the three patterns. The fact the brief built on it still holds,
by the spec-warden's wider grep: the spec says nothing on how `heroes` reads
its command line.

## Findings, in order of weight

### 1. A ratified ruling no seat cites: panel 235's R19, the interface of `add` and `fetch`. Route (a) as built changes it, and the `fetch` suite would read red

- **The ruling.** Panel 235's R19 (`docs/panel/235-dependencies…md:788-796`;
  ratified, issue 2329, closed 2026-11-07, read with `gh issue list`) fixes
  this, as goldens, "from the first version to the second": *"the verbs,
  their flags and the catalogue each writes, byte for byte; the error codes
  and texts; and the exit codes"*. The milestone this round works under,
  M-rebel-packages-manager, takes it as its acceptance
  (`docs/roadmap/milestones/M-rebel-packages-manager.md:12-14`): *"`heroes
  add` and `heroes fetch` written again in Heroes with Rebel, every golden of
  their interface (`tests/golden/fetch/`) passing unchanged"*.
- **Measured.** I ran the compiler-engineer's final build, `heroes-a3`, on
  the three refused lines of
  `tests/golden/fetch/fixedbugs-2541-a-flags-missing-address-is-told-with-its-article.case`.
  Argv refuses all three, so nothing is written.
  - `add json --index -C <dir>` changes from *`--index` needs an address:
    …* to *`--index` needs an address, and the word after it, `-C`, is a flag
    of `add`: …*. That is the golden's line 5.
  - `add json --tag -C <dir>` changes the same way. That is line 15.
  - `fetch -C` does not change. That is line 20.
  - `heroes-base` prints the golden's text for all three.
- **What the seats said.** The compiler-engineer writes *"Pins that move:
  **one**, `argv.hero:445-448` … **none** in the harness"*, and it never ran
  `fetch`. The spec-warden names this golden (C6) but cites lines "15, 20".
  The lines that move are 5 and 15.
- **R19 also fixes "their flags".** Route (a) gives `add`'s `--tag`,
  `--index`, `--as` and `--path` a second spelling, `--tag=v1` and so on.
- **The question nobody asked.** Does panel 267 amend R19 for `add` and
  `fetch`? If it does, the sitting says so and moves the goldens in the same
  commit. If not, the refusal's new wording, and perhaps the `=` form itself,
  stays off `add` and `fetch`. The `fetch` suite is owed on the final build
  either way; it is unrun.

### 2. "The compiler takes nothing of Rebel's code either way" contradicts the rule it cites, and the historian's point is the one that checks

- **The claim.** The compiler-engineer prices route (f) on that sentence and
  cites `.claude/rules/rebel.md` § The compiler does not use the library to
  write itself.
- **The rule's own text.** That section's next sentences (`rebel.md:21-25`)
  read: *"Decision 6 names the one exception it foresees, **the package
  manager written with Rebel**, on its own row of the chain,
  M-rebel-packages-manager; … when it lands panel 242's ruler binds what it
  takes"*. That is this round's milestone.
- **The route nobody built: (f) inside one binary.** Feature 2315 rewrites
  `add` and `fetch` with Rebel. If that rewrite read its arguments with
  Rebel's `flags`, `heroes` would hold two readers by two rules: `add --tag
  -x` read as a value, `build -o -x` refused. This is the historian's
  condition 5, and neither soundness seat answered it.
- **What would refuse it today.** Panel 242's R2 lets the compiler take a
  package only where its tree shrinks or a measured defect closes
  (`docs/panel/242-…md:140`). The `fetch` golden of finding 1 would also go
  red: it pins `--index -C` and `--tag -C` as refused.
- **The question to ask.** Which reader reads `add`'s and `fetch`'s
  arguments after feature 2315? Does panel 267's rule bind it?
- **The reverse of (f), unpriced by every seat.** Rebel's `flags` could take
  the guard instead. The compiler-engineer's reason for the difference,
  *"Rebel's `flags` reads a program's command line for users who expect
  getopt, while `heroes` is the command a model types"*, cites no source.
  Nothing read here says a Rebel program's user is not a model.

### 3. The guard is pinned by a suite, which both soundness seats say it is not

- **What the seats say.** The spec-warden: *"Today only `argv.hero:445` …
  pins the guard"*. Their pattern, re-run, prints nothing, as they say. But
  `-o --|-C --|--only --|--tag --|-o -[a-zA-Z]` cannot match `--tag -C` or
  `--index -C`. The compiler-engineer: *"No test pins what (e) and (c) give
  up"*.
- **The pin.** `git grep -nE -- '(--index|--tag|--as|--path|-C) -' --
  tests/golden/fetch` finds the 2541 case twice (`command:1,3`), and
  `fetch` reads it.
- **What that changes.** Route (c) would turn `fetch` red. Route (e) keeps
  both lines refused, since `-C` is a flag of `add`. So the
  compiler-engineer's sentence holds for (e) only. Their (e) finding, that
  `-o --release` and `-o -O3` are held by no test, stands.

### 4. The defect's true size is narrower than any seat states, and the spec-warden's 0 counts exactly it

- **Two facts in the code.** The guard reads one character: `starts_with_dash`
  at `compiler/cli/argv.hero:70-72` asks `cs[0] == "-"`. And `--only` is a
  plain substring match: `strings.holds` at `compiler/cli/verbs.hero:192`,
  with no trimming.
- **Run on `rebel/library/0.1.0/files/math/internal/bits.hero` with
  `heroes-base`:**
  - `--only "-1, the smallest"` exits 2, *needs a text*.
  - `--only " -1, the smallest"` exits 0 and selects the one title.
  - `--only " -1"` exits 0 and selects both.
- **So the one selection `--only` cannot make is a title that opens with
  `-`.** Starting the text one character earlier reaches every dash word
  inside a title. Re-counted: `git grep -hE '^ *test "' -- '*.hero' | wc -l`
  gives **24,456**. `'^ *test "-'` gives **0**, as the spec-warden says, and
  that is exactly the unreachable set. 325 titles hold a dash word inside;
  all are reachable today.
- **Overstated.** The compiler-engineer's table cell for `--only` ("dash-free
  spelling today: **none**") overstates for those 325.
- **What the sitting therefore decides.** Route (a) gives 14 long spellings
  (18 help rows) a second form, to reach one shape the tree holds 0 times in
  24,456.
- **Routes nobody priced that serve exactly that shape:**
  - (d′) the refusal names the one-character-earlier spelling, and only a
    title opening with `-` stays out of reach;
  - the spec-warden's (a′), `=` admitted only where the value opens with
    `-`, refused by its own seat;
  - (k) `--only` matched against the title as `heroes test` prints it, its
    quotes included: `--only '"--help'` opens with `"`. No new argv form;
    one matching rule changes;
  - (g)'s anchored `--only`, which the compiler-engineer called "no cheaper
    than (a)", unbuilt.
- **The question the sitting should put to the author in words.** The
  spec-warden waives Principle 0 under CLAUDE.md § Precedence, as amended
  2026-11-22: *"the most robust solution now always wins"*. Robustness there
  is design.md §1.12: no segfault, no memory corruption. No route touches
  that, and 2575 is class `improvement`. So the waiver reads "robust" as
  "most complete". That reading may be right, but it is the author's call,
  and the synthesis should say which reading it applies.

### 5. Contradictions between seats, and which can be checked

- **A test row against a prediction.** The spec-warden's C6 asks for a
  `suite_surface` row pinning `build x.hero -o --emit-c`. The
  compiler-engineer predicts that *"no row of
  `tests/harness/suite_surface.hero` … is edited by the landing's
  commits"*. Adopting C6 falsifies that prediction by construction. The
  synthesis picks where the pin lives: the module test, the compiler-engineer's
  condition 1, or `suite_surface`.
- **Where the difference from Rebel is written.** Three seats name three
  homes, against CLAUDE.md's one-place rule:
  - the compiler-engineer: `argv.hero`'s header;
  - the spec-warden: `.claude/rules/cli-surface.md` (C2);
  - the historian: `cli-surface.md` **and** `flags.hero`'s header.

  Editing `rebel/library/0.1.0/files/flags.hero` costs what nobody priced:
  the `rebel` suite, Rebel's own pipeline, and a path in `deploy-site.yml`'s
  `paths:` (`rebel/library/**`).
- **How `-o=x` is refused.**
  - The compiler-engineer: a message naming `-o <path>` (built).
  - The historian: "as unknown words".
  - The spec-warden: naming `-o <path>` and `./-x`.

  All three agree that it is refused, and differ only in the message.
- **The spec-warden on (e), against their own report.** Their P1 consequence
  lists (e) among the routes that "pay none". Their verdict says *"(e)
  alone still leaves `--only --help` unreachable"*. The compiler-engineer's
  run settles it (`build/p267/e-run.txt`): (e) accepts `--only '--help is
  the help'` at exit 0, and keeps refusing the bare word `--help`, which is
  in its exclusions. Both halves are true. The P1 sentence is wrong for
  bare-word values.
- **The compiler's key.**
  - The spec-warden: the sitting's `heroes-base` *"was not built from the
    sitting's sources"*.
  - The compiler-engineer: only the `library` row differs, being the
    compiling compiler's text.
  - `compiler/emit/provenance.hero:10-12` states the compiler-engineer's
    reading. The hook's mirror, `provenance.tree_sources('.')`, gives
    `76f409401d7507d7`, the key both seats' stage 2 carry. `heroes-base`
    says `0b0f88160f2fa982`.

  Which compiler built `heroes-base` is unrun. It moves no fact: both seats
  reproduced the brief's exits on the tree-keyed build. The synthesis should
  cite the seats' `76f409401d7507d7` runs.
- **The tag rule, cited by both.**
  - The spec-warden: `git_words.hero:40-41`. That is the line of the
    refusal's message; the rule's prose is lines 7-13.
  - The compiler-engineer: `:7-13`, `:23-49`.

  These are consistent.

### 6. The claims the coordinator asked me to check

- **The (e) veto run: verified by its log, not by the files.**
  - `build/p267/e-run.txt` reads `wrote --release`, exit 0, and `wrote
    -O3`, exit 0, then `files here: --release -O3 build`.
  - `e-run/` holds only `build/` now. The two files were removed before the
    a3 run, which the report does not say.
  - `diff argv.base.hero argv.e.hero` shows exactly the brief's (e): a
    `flag_word` true for a flag of the command, `--`, `--help` and `-h`,
    replacing `starts_with_dash` at line 172.
  - `heroes-e --version` gives `1ba6d3493a7f05e5`, as `stage2-e.log` says.
  - Neither `--release` nor `-O3` is a flag of any `heroes` command (`--help`
    grep: 0). So the veto's evidence also holds for a narrowing by the union
    of every command's flags.
- **+76 lines and `argv.hero` 305: verified.**
  - `ceiling.code_lines`, `lane-p267` against the compiler-engineer's copy:
    argv 272 → 305, argv_told 110 → 149, help 111 → 115, table 413 → 413.
    Total 906 → 982, +76.
  - The hook counts on the canonical form. Formatting each file with the
    tree-keyed compiler and counting again gives the same four numbers.
  - The ceiling is 300 with no `DECIDED` row. `BUDGETS` in
    `suite_layout.hero` names only `compiler/parse/`, and `layout_top`
    binds only the top of `compiler/`. So the 56-line `unheld` split meets
    no other rule.
- **0 of 24,456: verified**, and the right measure (finding 4).
- **`--tag` refused below argv: verified by reading** and by both seats'
  runs. `transport.hero:215-221`, `tag_commit`, calls `tag_said` before
  `git ls-remote` starts, and the comment says *"nothing else stands
  between a catalogue and git's arguments"*. `tag_said` refuses a part
  opening with `-` (`git_words.hero:40-41`).
- **The historian's sources marked verified: six re-read today, all as
  quoted.**
  - Red Hat 44007: reported 2001-06-08, CLOSED NOTABUG. Jelinek's *"No,
    getopt is right."* is comment 1, dated 2001-06-10. The page does not
    show who closed it.
  - cpython 53580: opened 2010-07-22. Closed *wont fix* 2021-12-26, then
    *not planned* 2026-10-21. The closing words are as quoted, and so is
    the 2025-08-22 *"`--foo=--`"* comment.
  - Swift `Option.swift`: the `.next`, `.unconditional` and
    `.scanningForValue` quotes hold.
  - clap 4.6.10: `allow_hyphen_values`, its error and its precedence
    warning hold.
  - Python 3.15.2 optparse, § Choosing an argument parsing library: all
    three quotes hold.
  - git 2.24.0 RelNotes on `--end-of-options`: holds.

  The historian's count, "of eleven readers, six" take the next word, is
  consistent with their list, and does not count `getopt_long`, which they
  mark unverified. Their `=x` reading of `-o=x`, unrun from that seat, is
  now run by two others: clang wrote `=y.o` (the compiler-engineer), and
  `gnu_getopt` reads `=x` (the spec-warden).
- **The spec-warden's C5, consumers not reached, closed by reading:**
  - `--path`: read in place (`fetch/add_wanted.hero:34`).
  - `--cut` and `--compare`: read in-process (`cli/mutate_recovery.hero`).
    The mutate children get `mirror + "/" + rel`, and `mirror` is `-o` +
    `/work/mirror` (`mutate/cut.hero:77`). `-o` keeps `./` under every
    route.
  - `--compiler`: the spawned program's name, which no spawn reads as an
    option.
  - `--library`: a search directory given to clang as `-L <dir>`, two words.
    That rests on the compiler-engineer's cited lines; unrun by me.

### 7. Found beside the question, for the coordinator (not 267's; unfiled)

- **About 330 of 1,187 tracked `.hero` files under `compiler/` and
  `tests/harness/` are not canonical at `9f6359342`.** This is the round's
  state, not one file's.
  - Census: `./heroes-base fmt <f> | cmp - <f>`, four at a time, 06:19:54 to
    06:20:07.
  - A sample re-asked with the tree-keyed compiler `76f409401d7507d7` agrees:
    `ast.hero`, `check/state.hero`, `suite_fetch.hero` and `fetch/add.hero`
    are not canonical; `argv_told.hero` is.
  - The cause is defect 2881's formatter change, `406e477e3`. The
    compiler-engineer saw only `argv.hero`.
  - The `canonical` suite is unrun, and should read red on the round.
- **`reading.hero:567`, red on base: by reading, a merge interaction rather
  than "this Mac".** This is a reading; the one-test run on the two merge
  commits is unrun.
  - Defect 2586's test (`7e4f0b9dc`) expects *"could not read <path>: the
    operating system's own reason is 13 …"*.
  - Defect 3032's repair (`d9391263b`) made the door return
    `stands.refused(path)` (`reading.hero:61-66`), worded *"a file stands
    there and the system refused to read it: …"* (`cli/stands.hero:204`).
  - Neither commit is an ancestor of the other, so the two lanes met at the
    round's merge.
  - If this reading holds, the test is red wherever mode 000 refuses (Linux,
    and macOS when not root), the CI's legs included. Defect 2586 is still
    open (`gh issue view 2586`).

### 8. Unrun, and owed before a landing

- **`fetch` on the final build.** I ran its two refused lines, not the suite.
- **The llm-ergonomist's blind reading.** The spec-warden's P1 and P2 are
  registered. P2, the second try after the message names the `=` form,
  decides whether (a)'s round-trip is one.
- **A platform question nobody asked: PowerShell.** Does it hand
  `--include=..\lib.d` or `--only=--a.b` to a native program as one word? One
  standard search found no source saying it splits a native argument.
  PowerShell issue 6292 concerns PowerShell's own commands. A platform fact
  is run on the box (CLAUDE.md § Verification), not inferred.
- **Who built the sitting's `heroes-base`**, and whether
  `.claude/hooks/guard_bash.py` would refuse a harness run with it in this
  tree, its key not being the tree's. That is an inference from
  `.claude/rules/verification.md`; unrun.
