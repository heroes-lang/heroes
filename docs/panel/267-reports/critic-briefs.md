# Panel 267: completeness critic, first pass over the briefs (2026-12-04, started about 01:40, stopped by the usage limit, resumed 05:11, written 05:15)

Read: `00-shared.md`, `compiler-engineer.md`, `historian.md`, `spec-warden.md`,
`267-reports/measured.txt`; `.claude/skills/panel/SKILL.md` steps 2, 3b, 3c.
Every fact below was run against the frozen tree `lane-p267` at `9f6359342`
(`git rev-parse HEAD`), with `./heroes-base` (`--version`: `heroes 0.7.0`,
`sources 0b0f88160f2fa982`, the brief's key). Nothing in the tree was edited
but this file.

## Verified (the command that settles each)

- Branch `lane-p267` at `9f63593425c3…` (`git rev-parse --abbrev-ref HEAD`, `git rev-parse HEAD`).
  Seats' copies `p267-compiler-engineer` and `p267-spec-warden` exist at `9f6359342` (`git worktree list`).
- Defect 2575: open, `kind:defect,class:improvement,area:cli`, title as the brief says (`gh issue view 2575`).
- The lane's stop file exists: `.claude/worktrees/rebel-scratch/logs/b41/cli/2575-stopped.md` (trunk root; `ls`).
- The four commands, re-run on `build/p267/t.hero`: exits **2, 2, 2, 0**, messages as quoted; the
  `help is the help` run selects both titles. `--only -` is refused too (exit 2), and no file `--emit-c` was written (`ls`).
- `heroes --help`: **24** rows match `^ +--?[a-zA-Z0-9-]+ <`, **18** of them `--`. The brief's regex as printed
  (`'^` then a line break, then `  --?…`) is ambiguous: with two spaces it counts **0**; the rows are indented six.
- `git check-ref-format "refs/tags/-x"` exit 0; `git check-ref-format --branch -x` exit 128.
- `panel 266-briefs/00-shared.md` § Rules for every seat exists (line 123), and names the lock
  `.claude/worktrees/rebel-scratch/locks/stage2-b`, which exists (`ls`).
- The spec states no command-line reading rule: `grep -n -- '--only\|-o <\|command line' spec/heroes-spec.md`
  finds only line 403 (`heroes test` prints a skipped test). The question to the spec-warden is answerable.

## Framing facts that are wrong, imprecise or unrun

1. **`measured.txt` does not carry the exits it is cited for.** Its first block prints `exit=` blank after all
   four commands; the second block has the exits but no output. Re-run here: 2, 2, 2, 0. Replace the first block.
2. **"24 value flags" (compiler-engineer brief) is 24 ROWS, not 24 flags.** `--help | grep -oE … | sort | uniq -c`:
   **16 distinct spellings**, 14 long and 2 short (`-o` ×3, `-C` ×3; `--include`, `--library` ×3 each). The lane's
   stop file says *19 flag rows*; the brief says 24. Neither says which count it is.
3. **"defect 349's ground" is mis-attributed.** Defect 349 is the EMPTY-value guard (`compiler/cli/argv.hero:175-178`,
   `argv_told.hero:98-103`). The guard that refuses `-o --emit-c` is `argv.hero:171`
   (`starts_with_dash(given[at + 1])`), present since the port, `a3cdfd71e`, 2026-08-17 (`git log -S`). It is
   pinned by the test at `argv.hero:445` (`add json --index -C app`). The compiler-engineer's "the guard of
   defect 349" sends it to the wrong lines.
4. **"no `=` form exists" is true of `heroes` only.** Rebel's own `flags` package
   (`rebel/library/0.1.0/files/flags.hero`, header lines 1-16; tests at `flags/internal/scan.hero:613-622`) already
   reads POSIX's and GNU's rules: `--name=value`, `-n=value`, `-nvalue`, `--` ending the options, `-` alone a
   positional, and **an option's value is the next argument whatever it is** (`-o -v` reads `-v`). So the project
   already ships a reader that takes routes (a), (b) and (c) together, and `heroes` refuses all three. No brief
   names it. The harness has a third reader, `tests/harness/gen_flags.hero`.
5. **Route (b) is framed as if `--` were free. It is not.** On `run`, `--` already means "the program's
   arguments" (`argv.hero:31-34`, `112-138`, author instruction 2026-08-12; `--help` row of `run`). The CI
   (`ci.yml:1557,1663,1780`, `texts.yml:238`, `rebel.yml:177`), the hooks (`guard_bash.py:493-495`, `844-846`)
   and every net invocation depend on it. On every other command `--` is refused today with a named message.
   (b) can therefore only mean "`--` ends the flags on commands that run nothing", or it collides on `run`.
6. **"`heroes add --tag` cannot be handed one today" is an inference** from `argv.hero:171`, unrun by the brief.
   It is sound by the code. Missing beside it: the tag reaches git as `"refs/tags/" + tag` after a `--`
   (`fetch/transport.hero:226-231`, `fetch/git_source.hero:93`), so a dash-leading tag is no git option at those
   calls. That is the safety fact route (a) needs. I enumerated only the `words: [...]` lines naming a tag.
7. **"every word opening with `-` is read as a flag"**: true except after `run`'s `--` (`argv.hero:117-138`).

## Routes nobody listed

- **(e) a narrowed guard**: take the next word unless it is a flag the command accepts (or `--help`/`-h`). The
  lane's own suggested message ("where the next word is no flag of the command") gestures at this. Cost to judge:
  a value's meaning then depends on the table, so adding a flag later refuses a command line that worked.
- **(f) one reading for the project**: `heroes` adopts the rules Rebel's `flags` already declares, so the
  project's two parsers agree. That is (a)+(c)+(b) minus `run`'s collision, or a stated reason why they differ.
- **(g) per-kind dash-free spellings, no new form**: `./-x` for paths, `--tag refs/tags/-x` accepted (today it
  would become `refs/tags/refs/tags/-x`), an anchored or exact `--only`. This is a complete form of (d).
- **(h) an attached short value**, `-o-x` / `-ofile` (getopt's), and what `-o=x` means. getopt reads the value as
  `=x`; Rebel's `flags` reads `x`.

## Seats handed facts they cannot check, or not handed facts they need

- No seat is told about Rebel's `flags`, run's `--`, or **panel 016** (`docs/panel/016-command-surface.md:50-62`).
  Panel 016 refused `--dump=<stage>` and recorded what the llm-ergonomist said an `=` form was worth. The lane says
  it is "no ruling on a value's spelling". The spec-warden should be pointed at it and at design.md §3.5 (line 929)
  and `.claude/rules/cli-surface.md:56-60`.
- **The llm-ergonomist is not seated.** This is a surface an LLM writes. The skill says "when in doubt take the
  full panel", and panel 016's ergonomist judged this exact `=` question. The shared brief should say which seats
  sit and what dropping the ergonomist (and ffi-pragmatist) gives up.
- The historian is not asked about the project's own precedent (Rebel's `flags`), nor about getopt's
  short-option `=` behaviour.
- The spec-warden's `--refresh` calls `https://api.anthropic.com/v1/messages/count_tokens`
  (`compiler/cli/refresh.hero:37`). The brief names it but does not say whether it is billed or give a budget,
  under rules that say "no paid run". Unverified here.

## Questions the sitting should ask

1. Should `heroes` and Rebel's `flags` read a command line by one rule? If not, which difference is deliberate?
2. What does `--` mean on a command that runs nothing, given `run`'s meaning?
3. Under (a): is `-o=x` accepted? Is the value `x` or `=x`? Does `-ox` exist?
4. Scope: flag values only, or also operands that open with `-` (`heroes new -x`, `heroes add -x`, a file
   `-x.hero`)? Route (b) widens to operands; the defect names values.
5. Should the refusal where the next word opens with `-` name the `=` form? If so, the message changes for every
   one of the 16 spellings. Which goldens and `suite_surface` rows pin the current text (`suite_surface.hero:499`,
   `shell.hero:2140`)?

## A slip of mine, said once

At about 05:13 I wrote the `--help` output to `/tmp/claude-501/p267-help.txt`, outside the repository root, and
removed it within the minute (`ls` then said no such file). Nothing else was written outside this file.
