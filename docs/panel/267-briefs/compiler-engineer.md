# Panel 267, compiler-engineer (read 00-shared.md first; rewritten 05:20 after the critic's first pass)

Your copy: `.claude/worktrees/p267-compiler-engineer/`; your veto stands on
soundness. Read `compiler/cli/argv.hero` and `compiler/cli/argv_told.hero`
whole, `compiler/cli/table.hero`'s flag rows, the dash guard at
`argv.hero:171` (not defect 349's, which is the empty-value guard at
`:175-178`), `run`'s `--` at `:31-34` and `:112-138`, and Rebel's
`rebel/library/0.1.0/files/flags.hero` with its scanner's tests
(`flags/internal/scan.hero:613-622`).

Build route (a) in your copy far enough that the numbers are real: each of the
16 spellings that take a value (24 help rows) takes `--flag=value`; say how a
short one, `-o` and `-C`, spells it, or why it does not, and what `-o=x`
reads; the dash guard kept, an empty value refused, the help showing the form.
Run the brief's commands (`docs/panel/267-reports/measured-rerun.txt`) and
`heroes add --tag=-x` on a fixture before and after, and a `heroes run` with
`--` to show it unchanged. Then price (e) and (f) the same way, at least far
enough to say what each costs and what breaks: the tests and goldens that pin
today's messages (`suite_surface.hero:499`, `shell.hero:2140`, and what a grep
finds beside them), the lines added, any module past its ceiling. Judge (b),
(c) and (h) against the dash guard and `run`'s `--`. Verdict, conditions,
prediction.
