# The task suite: metrics 2 and 4

Home of the rules a task is written by and of where the tasks live, since panel 226 (2026-10-20,
provisional pending the author's reading; design.md Part 11 items 2 and 4). The instrument that
reads a suite is `tests/harness/thesis.hero` (`heroes run tests/harness/thesis.hero -- tasks
<folder>` prints every task's digest and the suite's); what it measures and how is Part 11's, and
this page says only what a task is and where it stands.

## Two suites, two homes

- **The assistant's tasks, in clear**: `tests/thesis/`, labelled `assistant` in its `LABEL` file.
  They prove the instrument (`dry` grades their reference solutions and hand mutants, the trial runs
  on them) and **never enter a published number**: a suite the assistant wrote measures the
  assistant's priors (panel 011; the author's rule of 2026-08-24).
- **The author's tasks, held out**: `tests/thesis/held-out/` (its files land at the milestone's
  step 4, 2026-10-20), sealed in this public repository as `openssl enc -aes-256-cbc -pbkdf2`
  archives, three of them with three keys (`HEROES_TASKS_KEY` the suite, `HEROES_RESERVE_KEY` the
  reserve, `HEROES_RUNS_KEY` the runs' transcripts), base64 so the tree holds text; the
  ciphertext's sha256 beside each, since CBC does not authenticate; `hashes.txt` with the tasks'
  digests by number and never by a telling name; a README naming what is inside, why it is sealed,
  the licence (the project's), the two ways to read it (the key from the author on request, with
  the one condition of not republishing it, the delivery register beside; and the opening), and
  **the opening trigger**: within 30 days of the first `v*` release tagged after the first held-out
  run, or of the suite's being declared burned by the canary rule, whichever is first, the author
  commits the key and the tasks become readable in git's history (panel 226's R10). Until
  2026-10-20 this page said a held-out task lives outside the repository and that committing one
  burns it (issue 999); a sealed task is committed and not burned, and a key that is never public is
  what the seal rests on (BrowseComp's, which travelled with the data, was found by a model with
  search; the sitting's historian, `docs/panel/226-reports/historian.md`). **And no process holding
  a key runs a program**: the archive is opened by `unseal --sealed <file> --into <dir>` in a shell
  where the key is set, and graded, `dry <dir>` or `run <dir>`, in a shell where it is not; the
  grader refuses to run while a `HEROES_*_KEY` stands in its environment, because a program inside
  the sandbox reads another process's environment through `sysctl` (the sitting's ffi-pragmatist,
  measured). The CI does the same in two steps. **Every name of that shape is refused, read from
  the environment itself**, and only the tests' throwaway `HEROES_SEAL_TEST_KEY` is not, which
  seals a suite of the tests' own (`tests/harness/thesis_sandbox.hero`); until defect 2569 the
  grader refused only the five names this page gives, so a suite sealed under a sixth would have
  been graded beside its key. **And an archive is sealed or opened only under such a name**:
  `--key`, which `seal`, `unseal`, `tasks`, `dry` and `preregister` take, refuses a name of any
  other shape and the throwaway's (`tests/harness/thesis_args.hero`); until defect 2581 it took
  any variable, so a seal under `MY_SECRET` was a key the grader would run beside.

## The shape on disk

`<folder>/LABEL` (`assistant` or `held-out`), then one folder per task, `NN/`:

- `task.md`: the prose a model receives, and nothing else; a fixed comment line carrying the
  task's canary GUID (below);
- `cases/K.args`: one argument per line, the token `{dir}` standing for the folder the case's
  files are copied into; `cases/K.files/<name>`: the input files the arguments name, at most three;
  `cases/K.expected`: the expected stdout, then an ending line, `!exit: N` for a non-zero exit or
  `!panic: <text>` for an abort, in `tests/harness/expectation.hero`'s form; **`cases/0` is the
  visible example**, written into `task.md` too, and judged among the hidden ones;
- `reference.hero`: the author's or the assistant's solution, read by `dry` alone and never by the
  grader.

A task's digest is the sha256 of `task.md` and its cases in order; its prose digest the sha256 of
`task.md`; the suite's the sha256 of the task digests sorted.

## The rules a task is written by

- **One program**, `main.hero` with `main()`, no `use`, no `extern` (a program binding C would run
  as the grader's user; `refused_extern` is its bucket). Inputs arrive by `args()` and by at most
  three files whose paths are among the arguments; there is no stdin. Output is exact stdout and an
  exit code; stdout is compared byte for byte, `print` ending every line it writes with a line feed,
  and an output may be nothing, one empty line or any lines (`tests/harness/expectation.hero`);
  stderr is ignored.
- **4 to 8 hidden cases**: one empty, one malformed with the exit code the prose names, one large,
  sized so the reference runs in under a second; deterministic (a map's `keys` has no order, so a
  task that prints a map sorts it or says the order).
- **Prose in English, naming no construct**: no Heroes spelling, no rule of the thesis, no
  example of the specification, no shape of a solution; a sentence like *receives one argument* is
  the most a task says of the language.
- **Every choice point pinned or covered** (the blind reader of panel 226, who found 25 the three
  assistant tasks left open): the argument count and an unreadable input, with their exit codes;
  the trailing newline; CRLF; the character class of a *name* or a *word*; signs, `+5`, `007`
  and `--5`; overflow; the order of ties; an empty line in the middle; a case that is malformed
  only after good lines. Each is pinned by a sentence of the prose or covered by a hidden case, so
  a hidden failure is the language's and never a guess's.
- **A reference of 25 to 80 lines of code**, comment lines and blank lines not counted (the blank
  lines are the formatter's and the comments the writer's, and neither is the task's size), accepted
  by `check`, passing every case under `dry` in the strict arm and in the control arm.
- **For every mistake the task tempts, a hand mutant and the case that kills it**, kept beside the
  reference under `mutants/`: one program each, the reference with that mistake made, opening with
  three lines, `# mistake:` and the mistake, then `# strict:` and `# control:`, how that arm must
  end it: `compile_error <code>`; `<bucket> case <name>` for a bucket a case ends in
  (`compiled_wrong`, `abort`, `timeout`, `crash`), with the first case in order it fails; or
  `cases_pass` for a mistake that changes no output, which the strict arm refuses and the control
  arm runs as written. `dry` grades every mutant in its arm, the `brief` arm by the `strict` line,
  and is red where one ends otherwise or a task has none (`tests/harness/thesis_mutants.hero`).
- **Every held-out task is a trap** (decision 2172, the author's of 2026-10-21, on measurement
  049): it tempts at least one mistake that the strict arm refuses and that the control arm runs to
  a wrong output at exit 0 on a hidden case while it passes the visible one, shown by a hand mutant
  saying `# strict: compile_error <code>` and `# control: compiled_wrong case K`, `K` not `0`;
  `dry` is red on a held-out task that has none (`thesis_mutants.trap_refusal`). A mistake the
  visible example shows is caught in the control arm by the example and costs it a turn, never
  green@3: on the trial's ten tasks the one silent failure of a control arm was such a mistake, and
  of their forty mutants one had this shape and six were refused by the strict arm and shown by the
  example. The assistant's tasks are not held to it.
- **Spread over the surface**, counted over the held-out suite before the freeze: records in at
  least 6 tasks, a `variant` with at least 4 cases in at least 8, `T?` with propagation in at least
  8, `@` parameters in at least 5, maps in at least 6, a generic built-in taking a function value in
  at least 4; the tasks that tempt the plausible mistakes the mutation operators encode, every
  held-out task since decision 2172 (above), listed by number in `traps.txt` beside the suite and
  **reported stratified**, trap and not; and each task's classes, one line a task in `constructs.txt` beside it, its number
  then any of `record`, `variant`, `propagation`, `at-parameter`, `map` and `function-value`, so
  the primary is reported per class and class-weighted beside the flat aggregate (panel 009's
  spec-warden). Both by number and never by a telling name, as `hashes.txt` is; the run lists the
  tasks it ran in `<out>/tasks.txt`, which ties each verdict to its number
  (`tests/harness/thesis_strata.hero`).
- **A difficulty target** from the trial: `green@1` in the strict arm on Sonnet 5.5 between 0.3
  and 0.7 for the median task; the held-out suite's distribution compared with it before the
  freeze, by the reference solutions' shape and the trial's rates, never by running a model on a
  held-out task.
- **A blind second reader** before the freeze: a reader given the prose and the cases alone, not
  the construct the task aims at and not the reference, says what the prose leaves open; what they
  find is pinned or covered.

## A package task: the paired run's suite (task 2300)

Panel 234's R14 asked a paired run at M-core-packages' close, measuring what a library of packages
buys a model; that row was retired into M-rebel-library, so no close holds the run, and the
instrument written for it (decision 2562) went to that milestone's decision 15, building Rebel as a
measure of how well models write Heroes (the register,
https://github.com/heroes-lang/heroes/issues/2610, item 7; noted 2026-11-20). The instrument as it
stands: one compiler, one specification, one sealed suite of package tasks the author writes, twenty
and ten in reserve, and two arms that differ in the packages alone, `--context spec` against
`--context tests/thesis/contexts/spec-and-cards.md` (none stands on 2026-11-20), whose first line places the package tree
beside every answer of that context and of no other (`tests/thesis/contexts/README.md`). A package
task keeps every rule above, its prose naming no package, so one `task.md` serves both arms (the
spec-warden's § 8); its natural program uses a package of Rebel, and it carries one file more:

- **`reference-packages.hero`**, the task solved over the packages, beside `reference.hero`, which
  stays its solution without them and the one the size rule reads; the rule *no `use`* is the bare
  reference's, and this one names its packages by `use <rebel>/...`. `dry <folder> --packages
  <tree>` grades it with the tree beside it, and every mutant with the tree beside it too, red where
  it is missing, where it names no package by a `use <...>` line (a task the packages do not touch is
  replaced from the reserve before the freeze, the spec-warden's condition) or where a case fails;
  `dry <folder>` without the tree grades `reference.hero`. Both, in the strict and the control arm,
  are green before the freeze.
- **The tree** is a folder holding `heroes.toml` and `heroes.packages/` as `heroes add` leaves
  them, every entry pinned by a `sum` (`tests/harness/thesis_packages.hero`): the grader copies the
  two beside `answer.hero`, and `binds_c` stays on the answer's own text, so a package's `extern`
  builds and an answer's is `refused_extern`. A tree beside a program that names no package changes
  nothing, since such a program reads no catalogue.
- **The keys**: the package suite and its reserve are sealed under keys of their own,
  `HEROES_PACKAGES_KEY` and `HEROES_PACKAGES_RESERVE_KEY`, which the grader refuses to run beside as
  it refuses the held-out suite's: that suite's key is committed when it opens, and a suite sealed
  under it would open with it.
- **The report** sets each context against the first the run lists, the cards' minus `spec`, by green
  at the first turn, the primary as the spec-warden registered it, by green by turn 3 and by silent
  by turn 3, each with the bootstrap's interval over tasks and McNemar's p
  (`tests/harness/thesis_contexts.hero`); `--primary` names the pre-registered row.

What the instrument cannot give a package task, said here so no task asks it: the sandbox denies the
network and a fork (panel 226's R11), so a package that opens a socket has no task; the HTTP client
of the packages the instrument was first written against read no `file://` address, which the
spec-warden's § 8 expected for its case, and Rebel's is unasked; and a package
carrying a file that is not text is refused by the tree's digest, which reads every placed file as
text.

## The canary

A suite GUID in `LABEL`'s second line and a per-task GUID in the fixed comment of every `task.md`.
Before a run, `canary-probe` asks each model to complete each prefix and records the answer. **A
per-task GUID completed exactly burns that task**, replaced by the next of the reserve in order;
**the suite GUID completed exactly stops the run** and the author reads, since the suite GUID can
be learnt from this repository as BIG-bench's can and the per-task one exists in one sealed file
alone. The Heroes-only spellings (`@=`, `???`, `.must()`, `fail(code:`) are grepped in a model's
code blocks under the `none` context, never in its prose, and a hidden case passed under `none`
is reported as knowledge of the language with the rule of three, not as a burned task: all four
listed models declare a training cutoff of June 2026, before this repository was public.

## Adjudication, pre-registered

- A task found ambiguous after the run (two correct readings of its prose that differ on a hidden
  case) is replaced by the next reserve task in order, the decision taken by a reader who has not
  seen the arms' verdicts, two readers and their agreement recorded.
- A sample with no answer after the transport's retries is excluded from every arm.
- A sample whose program `check` accepted and `build` refused (`build_failed`) is excluded,
  refiled as a compiler defect, and reported in a table of its own; panel 226's R1 expects the
  table empty once `build --permissive` performs every dropped rule's meaning.
- Nothing is resampled in silence: every exclusion is counted in the report's flow table,
  attempted → answered → extracted → compiled → ran → green, per arm.

## History

Until 2026-10-21 the spread asked at least 5 trap tasks of the 40 (ten better); decision 2172 made
every held-out task one, after the trial read green@3 at 30 of 30 in every arm for Sonnet 5.5 and
Opus 5.5 on tasks that tempted no mistake the visible example would not show (measurement 049).

Until 2026-10-20 this page said: target 20 frozen tasks, author-confirmed, one file per task held
outside this repository; 0 tasks, the 5 unreviewed assistant drafts pruned 2026-08-03; up to 5
assistant-drafted and ratified in `/decide`, 15 author-written; the live item in
`docs/work/SCHEDULED.md` (retired 2026-09-12), keyed to M-guide-book (the author's `8b` of
2026-08-24). The author-written rule stands; the count, the home and the format are panel 226's.
