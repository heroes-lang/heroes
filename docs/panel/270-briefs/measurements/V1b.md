# V1b: what an older `heroes` says on today's Rebel code

Measured 2026-12-09, by 22:46:51, by TOOLCHAIN, on this Mac (Darwin 27.2,
arm64), load average 8.66 (ISSUES's gate running; nothing here is timed).

## Why V1 did not discriminate

V1 checked three of today's Rebel examples with the compiler of `v0.7.0` and
read no error: `v0.7.0`'s seed is the seed HEAD builds from (V1.md). So the
question *what does a user with an older `heroes` see* needs an older compiler.

## The compiler

```sh
S=.claude/worktrees/toolchain-open-scratch/r-run/v1b
git rev-parse v0.6.0^{commit}          # 265e11e7f76a29a95fefac41e1aa9df779045b32
git archive v0.6.0 seed runtime | tar -x -C $S
cd $S && clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-060
./heroes-060 --version                 # heroes 0.6.0 / sources 1a1e340778db789a
```

Release dates, `git log -1 --format='%h %ad' --date=short <tag>`:
`v0.5.0` 63137e422 2026-10-25, `v0.6.0` 265e11e7f 2026-11-03,
`v0.7.0` 604f28486 2026-12-06. Between `v0.6.0` and `v0.7.0` the spec moved by
37 commits, `+87 -34` lines (`git diff --stat v0.6.0 v0.7.0 -- spec/heroes-spec.md`).

## The run

The three examples of V1 (`r-run/v1/{agent,ini,minidb}`: `main.hero` and a
`heroes.toml` whose `[dependencies.rebel]` is a `path` entry to the lane's
`rebel/library/0.1.0/files`), copied to `r-run/v1b/<example>/`, each checked
with `../heroes-060 check main.hero` from its folder.

| example | exit | first message |
|---|---|---|
| ini | 1 | `error[expected_module_name]: expected the module's name after `use`, found `<` — `use geom`, which reads `geom.hero` beside this file`, at `main.hero:30:1`, `use <rebel>/strings` |
| agent | 1 | the same, at `main.hero:55:1`, `use <rebel>/flags` |
| minidb | 1 | the same, at `main.hero:53:1`, `use <rebel>/errors` |

`check.err` holds 8 lines for `ini`: the one error and nothing else.

## What the bracketed `use` is, and when it came

`git log -S'use <' --reverse -- spec/heroes-spec.md`: first at `301ce606c`,
2026-11-08, *M-package-manager step 3: the catalogue, read all or nothing, and a
bracketed `use` resolved through it*; the tags containing it begin at
`m-package-manager`. So `v0.6.0` (2026-11-03) predates packages entirely: it is
a compiler with no catalogue, and this run measures **a pre-package compiler
meeting a package**, not a package-aware compiler meeting a newer form.

## What it shows, and what it does not

- **Measured**: a compiler older than a form a program uses refuses at the
  first such form with the parser's generic message, and the message's hint
  points at a local file (`use geom`). Nothing in it names the compiler's
  release, the form's release or an upgrade. It is design.md §4.17's promise
  (*everything needed to fix the mistake*) failing in the one case where the
  mistake is the toolchain's age, a fact the old compiler cannot know.
- **Not measured, and not measurable today**: what `v0.7.0` says on a package
  using a form newer than `v0.7.0`, because no such form exists yet (HEAD's
  seed is `v0.7.0`'s). The first release after `v0.7.0` that adds a form makes
  it measurable; until then the sitting's question 5 has one data point, and it
  is the pre-package one above.
- **INFERENCE, a question rather than a premise**: a package declaring the
  oldest `heroes` it needs would let the newer compiler's catalogue say so
  before parsing, but an OLDER compiler, the one that meets the problem, reads
  the declaration only if it already knows the field. So a declared minimum
  helps from the first release that reads it onward, never backward; and
  `compiler/module/catalogue.hero:8-13` and CLAUDE.md § 2 refuse *a declared
  version* before `1.0.0`. The sitting weighs this against the alternative of
  a better message for an unknown form, which needs no declaration.

*Corrected 2026-12-10 at 00:05 by the coordinator, on panel 270's completeness critic's second pass (`docs/panel/270-reports/critic-reports.md` § 1): this line said `about 22:45-22:50`, later than the file's save time, 22:46:51 (`ls -lT`); the time it gives now is that save time.*
