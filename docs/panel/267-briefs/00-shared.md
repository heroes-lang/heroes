# Panel 267: shared brief (BIG BANG, 2026-12-04; first written 01:39, rewritten 05:20 after the critic's first pass, `docs/panel/267-reports/critic-briefs.md`, whose seven framing facts the first version got wrong, imprecise or unrun)

Read this first, then your own brief. The sitting's tree: branch `lane-p267`
at `9f6359342` (batch 40's and 41's round), frozen until the synthesis. Every
number carries its command; a fact not run says so.

## The question

**Defect 2575** (`gh issue view 2575`, class `improvement`, area `cli`): *no
flag's value can start with a dash.* Lane b41-cli stopped on it as a
sitting's ground, because a repair changes how `heroes` reads its command
line (CLAUDE.md § 4, the tool surface):
`.claude/worktrees/rebel-scratch/logs/b41/cli/2575-stopped.md` (from the
repository's root).

## Measured for this brief

Rerun at 05:17:54, compiler `sources 0b0f88160f2fa982` (`./heroes-base` in
the sitting's tree), every exit in the file:
`docs/panel/267-reports/measured-rerun.txt`. The first run, 01:38,
`measured.txt`, printed its first block's exits blank; its second block
agrees with the rerun. The program is `build/p267/t.hero`, two tests titled
`--help is the help` and `the help is the help`.

- `heroes test t.hero --only "--help is the help"`: exit 2, *`--only` needs a
  text*; `--only -` is refused the same way, exit 2.
- `heroes test t.hero --only=--help`: exit 2, *`test` does not accept
  `--only=--help`*: `heroes` reads no `=` form.
- `heroes build t.hero -o --emit-c`: exit 2, *`-o` needs a path*, and no file
  named `--emit-c` is written. The guard is `compiler/cli/argv.hero:171`,
  `starts_with_dash(given[at + 1])`, pinned by the test at `argv.hero:445`
  (`add json --index -C app`); in the tree at least since 2026-08-17 (the
  critic's reading of `a3cdfd71e`; `git log -S` on today's spelling reaches
  the nesting move `8a48764f8`, 2026-09-02). **Defect 349 is the next guard,
  the EMPTY value** (`argv.hero:175-178`, `argv_told.hero:98-103`): the
  first version of this brief called the dash guard 349's, which it is not.
- `heroes test t.hero --only "help is the help"`: exit 0, and it selects BOTH
  tests: `--only` holds a substring, so a dash can be what tells two titles
  apart.
- `heroes --help`: **24 rows** of a flag that takes a value (`grep -cE '^
  +--?[a-zA-Z0-9-]+ <'`, the rows indented six spaces), 18 of them long;
  **16 distinct spellings**, 14 long and 2 short (`-o` and `-C`; `-o`, `-C`,
  `--include` and `--library` three rows each). The lane's stop file says 19
  rows; that count is unrun here.
- `git check-ref-format "refs/tags/-x"`: exit 0, so a git tag may open with a
  dash. That `heroes add --tag -x` cannot take one is read from
  `argv.hero:171`, **unrun**. Beside it, the safety fact a route that admits
  it needs: the tag reaches git as `"refs/tags/" + tag` after a `--`
  (`compiler/fetch/transport.hero:226-231`, `compiler/fetch/git_source.hero:93`),
  so a tag opening with a dash is no git option at those calls.

## What already exists, and the first version did not say

- **`--` is not free.** On `run` it means *the program's arguments follow*
  (`argv.hero:31-34` and `:112-138`, the author's instruction of
  2026-08-12; `run`'s row of `--help`); the CI (`.github/workflows/ci.yml`,
  `texts.yml`, `rebel.yml`), the hooks (`.claude/hooks/guard_bash.py`) and
  every run of the net (`heroes run tests/harness/main.hero -- ./heroes`)
  rest on it. On every other command `--` is refused today with a named
  message. So *every word opening with `-` is read as a flag* holds except
  after `run`'s `--`.
- **Rebel's own `flags` package already reads a command line by POSIX's and
  GNU's rules** (`rebel/library/0.1.0/files/flags.hero`, its header lines
  1-16; tests at `flags/internal/scan.hero:613-622`): `--name value` and
  `--name=value`, `-n value`, `-nvalue` and `-n=value`, `--` ending the
  options, `-` alone a positional, and **an option's value is the argument
  after it, whatever it is** (`-o -v` reads `-v`, `-o --` reads `--`). The
  project ships one reader that takes routes (a), (b) and (c) together and
  one, `heroes`, that refuses all three. The harness has a third,
  `tests/harness/gen_flags.hero`.
- **Panel 016** (`docs/panel/016-command-surface.md`, its § What changed the
  proposal, lines 50-62) refused `--dump=<stage>` in favour of design.md
  §3.5's hyphenated spellings (`docs/design.md:929`, § 3.5 The tool is one
  command) and recorded what its llm-ergonomist said an `=` form was worth.
  The lane's stop file says the project holds no ruling on a value's
  spelling: read panel 016 and say whether that holds.
- `.claude/rules/cli-surface.md` § One command: the stopping rule (a flag
  enters if the fixpoint, the golden harness or Part 11's harness must type
  it, or by a measured Part 11 effect) and *one argv table parses the
  arguments and prints the help*.
- The current messages are pinned: `tests/harness/suite_surface.hero:499`
  and `tests/harness/shell.hero:2140` (the critic's pointers, to check).

## The routes (ask what would make one nobody listed exist)

- **(a)** `--<flag>=<value>` for every flag that takes a value, the word after
  `=` the value whatever it opens with, an empty one refused as `-o ""` is;
  the two-word form unchanged with its guard; its refusal, where the next
  word opens with `-`, naming the `=` form (lane b41-cli's recommendation);
- **(b)** `--` ends the flags, the words after it values or operands; it
  collides with `run`'s `--` unless it means that only on commands that run
  nothing;
- **(c)** a value flag takes the next word whatever it opens with (drops the
  guard of `-o --emit-c`; Rebel's `flags` reads this way);
- **(d)** conservative: the message alone names `./-x` and a part of the
  title, `--tag -x` and a dash-distinguished `--only` text staying
  unreachable;
- **(e)** a narrowed guard: take the next word unless it is a flag the
  command accepts (or `-h`/`--help`); its cost, a value's meaning resting on
  the table, so a flag added later refuses a command line that worked;
- **(f)** one reading for the project: `heroes` adopts the rules Rebel's
  `flags` declares, (a) with (c) and with (b) less `run`'s collision, or a
  stated reason why the two differ;
- **(g)** dash-free spellings per kind of value, no new form: `./-x` for a
  path, `--tag refs/tags/-x` accepted (today it would become
  `refs/tags/refs/tags/-x`), an anchored or exact `--only`; a complete form
  of (d);
- **(h)** an attached short value, `-o-x` or `-ofile` (getopt's), and what
  `-o=x` means: getopt reads the value `=x`, Rebel's `flags` reads `x`.

## The questions the sitting must answer

1. Should `heroes` and Rebel's `flags` read a command line by one rule? If
   not, which difference is deliberate, and where is it written?
2. What does `--` mean on a command that runs nothing, given `run`'s?
3. Under (a): is `-o=x` accepted, is its value `x` or `=x`, does `-ox` exist?
4. Scope: flag values only, or also operands that open with `-` (`heroes new
   -x`, `heroes add -x`, a file `-x.hero`)? (b) widens to operands; the
   defect names values.
5. Does the refusal where the next word opens with `-` name the `=` form? Then
   the message changes for every one of the 16 spellings: which goldens and
   `suite_surface` rows pin today's text?

## Who sits

Three seats: **compiler-engineer** (veto on soundness), **spec-warden** (veto
on the budget), **historian** (advisory). **Not seated**: the
**ffi-pragmatist**, since no C binding and no runtime change is in any route
(what that gives up: nobody compiles a C reader of the flags, which no route
needs); and the **llm-ergonomist**, whose blind reading is a paid run put to
the author with panel 266's and not answered: this is a surface a model
writes, and panel 016's ergonomist judged this very `=` question, so what is
lost is the reader-facing test of whether a model writes `--only=-x` or
`--only -x`; the synthesis says so, and it runs against the adopted form
before the landing's push if the author pays for it.

## Rules for every seat

As panel 266's (`docs/panel/266-briefs/00-shared.md` § Rules for every seat):
your own copy `.claude/worktrees/p267-<seat>/` (a detached worktree of
`9f6359342` the coordinator made), your compiler built there from the seed,
`clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`, and stage 2
only under the lock `stage2-b` (`lockf -k
/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/rebel-scratch/locks/stage2-b
./heroes build compiler/main.hero -o heroes-next`); never another seat's
folder; your report as you go to `docs/panel/267-reports/<seat>.md` in the
sitting's tree and nothing else there; no file outside the repository's root
(not `/tmp`: the critic slipped there once); no paid run but what your brief
names; no credential printed; no GitHub write; a process stopped by its PID
only. End with a verdict (adopt / adopt with conditions / refuse; a veto
only where your seat has one), your conditions, and one falsifiable
prediction with the milestone at which it becomes checkable.
