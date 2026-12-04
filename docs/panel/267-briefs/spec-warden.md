# Panel 267, spec-warden (read 00-shared.md first; rewritten 05:20 after the critic's first pass)

Your ceiling is the indicator and Principle 0's burden of proof. Does the
specification, design.md or `.claude/rules/cli-surface.md` state how `heroes`
reads its command line, or any flag's spelling? Grep, and say what you
searched: the critic's `grep -n -- '--only\|-o <\|command line'
spec/heroes-spec.md` found only line 403. Read panel 016
(`docs/panel/016-command-surface.md`, lines 50-62, `--dump=<stage>` refused
for §3.5's spellings) and design.md §3.5 (`docs/design.md:929`): is either a
ruling on a value's spelling that (a), (c), (e) or (f) would amend?

Does the adopted form need a spec sentence, a design.md line, or neither?
Price whatever it needs with `./heroes measure spec/heroes-spec.md` from your
copy's root, the path written literally so, and at most one `--refresh`, with
the trunk's `.env` key read in a subshell and never printed: it asks
`https://api.anthropic.com/v1/messages/count_tokens`
(`compiler/cli/refresh.hero:37`), which counts and generates nothing; one call,
as panel 266's spec-warden made. Principle 0: is a second spelling of a value
a form the tool needs, and does one reading shared with Rebel's `flags` (route
(f)) count as the tool's need or the library's? Register your prediction for
the blind reading in your report before anything else, so it stands if the
author pays for that seat. Verdict, conditions, prediction.
