# Panel 267: a long flag's value may be written after an equals sign, and a forgotten value is still refused

**Status: provisional, author ratification pending.** Convened 2026-12-04 at about
01:39 by the coordinator of M-rebel-packages-manager's batches (BIG BANG), under the
author's *panel sì* of 2026-12-03 for this milestone; the seats sat from about 05:20
after the usage limit, the synthesis written at about 06:30. The sitting's tree:
`9f6359342` (batch 40's round). Briefs: `docs/panel/267-briefs/`; reports:
`docs/panel/267-reports/`.

## The proposal, as put to the seats

**Defect 2575** (class `improvement`, area `cli`): *no flag's value can start with a
dash.* Lane b41-cli stopped on it as a sitting's ground, a repair changing how `heroes`
reads its command line (CLAUDE.md § 4, the tool surface), and recommended route (a):
`--<flag>=<value>` for every flag that takes a value, the word after `=` the value
whatever it opens with, the two-word form unchanged with its guard, an empty value
refused as `-o ""` is. Routes (b) to (h) are in `267-briefs/00-shared.md`.

## How it sat

Three seats: compiler-engineer, spec-warden, historian (advisory). **The ffi-pragmatist
did not sit**, no route touching a C binding or the runtime. **The llm-ergonomist did
not sit**: its blind reading is a paid run, put to the author with panel 266's at about
21:12 on 2026-12-03 and not answered; what that loses is below. **The completeness
critic read the briefs first and failed seven of the coordinator's framing facts**
(`267-reports/critic-briefs.md`): `measured.txt`'s blank exits; 24 help rows read as
24 flags (16 spellings); the dash guard (`argv.hero:171`) called defect 349's, which
is the empty-value guard; Rebel's `flags` package, which already reads `--name=value`,
unnamed; `run`'s `--` unnamed; `--tag -x` asserted unreachable and unrun; and routes
(e) to (h) missing. The measurements were rerun at 05:17 with every exit kept
(`267-reports/measured-rerun.txt`) and the briefs rewritten at 05:20 before any seat
started. The critic's second pass: `267-reports/critic-reports.md`, which also
corrects its own first pass (the spec grep it reported at line 403 finds nothing).

## The verdicts

| seat | verdict | ground | cost or delta | prediction |
|---|---|---|---|---|
| compiler-engineer | approve (a) with conditions; **veto** (c), (e), (h) and (f) taken whole; refuse (b) | soundness: the strictness `argv.hero`'s header promises (lines 6-10) and panel 016's ledger | +76 code lines in `compiler/cli/`, `argv.hero` 272 to 305 (ceiling 300: a split owed) | at M-rebel-packages-manager's tag the four modules and the split one hold at most 1,000 layout lines, each under its ceiling, and no row of `suite_surface.hero` or line of `shell.hero` edited |
| spec-warden | adopt (a) with conditions, no veto; would veto (c), (e) alone, (f) whole | §1.2, §1.6, Principle 0 | spec 14,517 to 14,517 real (one `--refresh` at 05:30, digest `1a478758226c55a1`) | at the first `m-*` tag after the landing no `heroes` command in `.github`, the hooks, the skills, the harness, `ROADMAP.md` or `CLAUDE.md` uses the `=` form but the landing's own tests |
| historian (advisory) | (a) with the refusal kept; no (e); `-o=x` and `-ox` refused; (f)'s second half; (b) out | precedent | none | at M-package-index no indexed package carries a git tag that opens with `-` |

## What was measured

- **The need is `--only` alone, and narrower than the defect.** Every path or folder
  value reaches a dash-led name as `./-x` (run on `-o`, `--include`, `-C`); `--tag -x`
  is refused one layer below the reader on purpose, `compiler/fetch/git_words.hero`,
  and `git tag -- -x` itself exits 128 (both soundness seats); the counts, `--as`,
  `--index`, `--family` and `--operator` refuse a leading dash in their own readers.
  And `--only " -1, the smallest"` selects at exit 0 (the critic): the guard reads the
  first character, so the one title `--only` cannot reach is one that **opens** with
  `-`, and 0 of the tree's 24,456 test titles do (the spec-warden, recounted by the
  critic).
- **(e) built and run** (compiler-engineer): `heroes build t.hero -o --release` and
  `-o -O3` each wrote a file of that name at exit 0, the base refusing both. No test
  pins what (e) gives up. (c) by reading writes `--emit-c` the same way; (h) reads
  `-o2`, a typo of `-O2`, as the file `2`.
- **(a) built** (compiler-engineer): `=` on long flags; the compiler's tests 2,435 with
  1 failed (`module/reading.hero:567`, red on the base too: defects 2586 and 3032
  meeting, repaired in the round at `dc337b300`); `surface` 476 and 0.
- **What (a) as built moves** (the critic, run): lines 5 and 15 of
  `tests/golden/fetch/fixedbugs-2541-a-flags-missing-address-is-told-with-its-article.case/expected`,
  the refusals of `--index -C` and `--tag -C`, change wording, so `fetch` reads red.
  Those texts are panel 235's **R19**, ratified: the verbs, their flags *and the error
  codes and texts* of `add` and `fetch`, byte for byte, fixed from the first version of
  the package manager to the second, which is this milestone. No seat cited R19.
- **The spec** says nothing of how `heroes` reads its command line; design.md §3.5 and
  panel 016 rule flag names, not a value's spelling (the spec-warden). The help's two
  lines cost 40 vendored tokens, outside §1.6.

## Disagreements

1. **Principle 0.** The need is one shape the tree holds 0 times. The spec-warden
   waives Principle 0 under the author's amendment of 2026-11-22 (*the most robust
   solution now always wins*); the critic asks whether that amendment reaches a choice
   where no robustness class (a crash, a corruption, a wrong value) is at stake, or
   whether "robust" here reads as "complete". **The author's word** (the decision's
   question 2).
2. **Where the rule is written.** Three homes were named: `argv.hero`'s header (the
   compiler-engineer), `.claude/rules/cli-surface.md`'s contract paragraph (the
   spec-warden), Rebel's `flags.hero` (the historian, as one side of the difference).
   The critic: editing `flags.hero` starts the `rebel` suite, Rebel's pipeline and the
   site's deploy, unpriced.
3. **A `suite_surface` row for the guard** (the spec-warden's C6) falsifies the
   compiler-engineer's prediction by construction (the critic).
4. **Two readers in one binary.** The compiler-engineer's case against (f) rests on
   *the compiler takes nothing of Rebel's code*; `.claude/rules/rebel.md` names one
   exception, the package manager written with Rebel, this milestone. So `add` and
   `fetch`, rewritten with Rebel, could read their arguments with Rebel's `flags`: a
   route nobody built (the historian raised it; the critic).

## The resolution (provisional, author ratification pending)

**R1, route (a): a long flag that takes a value takes it after `=` too.**
`--<flag>=<value>`, the value everything after the first `=`, whatever it opens with,
on every long flag that takes a value; the two-word form unchanged. Its conditions,
the compiler-engineer's and the spec-warden's together:
- the guard on the next word stays for every value flag, judged by its first character
  alone and never by the command's table (the veto of (e)); a test pins words that are
  no flag of any command, `--release` and `-O3`, and a `surface` row pins `-o
  --emit-c` at exit 2 with no file written (the spec-warden's C6, adopted; the
  compiler-engineer's prediction is scored against the resolution as adopted, its
  second clause falsified by construction, which this line says);
- `=` on long flags only: `-o=x`, `-C=x` and `-ox` refused, their message naming the
  two-word form (clang reads `-o=y.o` as the file `=y.o`; `getopt` reads `=x`);
- an empty value after `=` refused as defect 349 refuses one; an `=` on a flag that
  takes no value refused; a flag given twice across the two spellings refused as
  defect 2536 refuses it; the directory probe asked of a value given either way;
- `run`'s `--` unchanged, and nothing after it split at `=`;
- the non-UTF-8 message reads `--flag=<bytes>` as a value;
- the help shows the form in two lines, and `--operator`'s placeholder becomes `<id>`;
- `argv.hero` brought back under its ceiling by a split (its non-UTF-8 teller,
  `unheld`, to a module of its own), never by an exception.

**R2: panel 235's R19 is kept byte for byte.** Where the next word is a flag the
command takes, the refusal is a forgotten value and keeps today's text, with no hint:
`fetch`'s goldens pass unchanged at the landing, the `fetch` suite run whole. The hint
naming `--<flag>=` (or `./` for a path) appears only where the next word is no flag of
the command and the flag's reader accepts a value that opens with `-`. `add` and
`fetch` take the `=` form as every verb does, one reading for the whole command; a new
case of the `fetch` form pins `--index=` and `--tag=`, so the second version keeps it.
That case widens what R19 fixes by one spelling and changes no byte R19 fixed, which
the decision says so the author can refuse it (question 3).

**R3: one reader for `heroes`, and the difference from Rebel's `flags` written once.**
`.claude/rules/cli-surface.md` already says *one argv table parses the arguments and
prints the help*: so the package manager's verbs, rewritten with Rebel, keep `heroes`'
reader, and Rebel's `flags` reads no argument of `heroes`. The rule of reading, and
each deliberate difference from Rebel's `flags` with its reason (the dash guard, the
empty value, attached short values, `-O0`/`-O2` as words), is written once, in
`.claude/rules/cli-surface.md`'s contract paragraph; `argv.hero`'s header cites it.
`flags.hero` is not touched.

**R4: the specification and design.md stay byte-equal.** No seat asked for a
sentence.

**What conservative would have been**, recorded so the author can choose it
(CLAUDE.md § 4): the refusal's message alone, naming `./-x` for a path and a part of
the title for `--only` (route (d)), or `=` on `--only` alone; both leave the one
unreachable shape, a title that opens with `-`, as it is, and the second makes two
rules for one command line. Not adopted: (a) gives every long flag one rule, which a
reader (or a model) learns once, at 76 lines and no spec token.

**What a veto compels**: the compiler-engineer's vetoes of (c), (e), (h) and (f) taken
whole stand against any later route that brings them back.

**Defect 2575** closes on R1 to R3 at the landing, in a lane of its own.

## Prior art

- **R1**: Rust's clap reads a long flag's value after `=` and accepts a separate value
  that opens with `-` only where an argument allows it (the historian, verified; re-read
  by the coordinator 2026-12-04, `src/_concepts.rs` of clap 4.5.53).

## The blind seat that did not sit

The llm-ergonomist's paid run was not answered. What the sitting loses: whether a model
reading the help and the refusal writes `--only=-x`, writes `--only -x` again, or
rewrites a correct command line in vain; the spec-warden's predictions for it (P1: at
least 80% of first tries write the two-word form; P2: under (a), at least 90% of the
refused tries succeed at the second) stay registered and unscored. If the author pays
for it, it runs against R1's built help and message before the landing's push.

## Unrun

The `fetch` suite on the built (a) (the critic ran its two lines by hand); whether
PowerShell hands `--x=…` to a native program as one word (owed on the Windows box at
the landing); the blind reading.

## Predictions to score

- **compiler-engineer**: at M-rebel-packages-manager's tag, the four modules and the
  split one at most 1,000 layout lines, each under its ceiling (its second clause,
  no `suite_surface` row edited, falsified by R1's adopted C6, said above).
- **spec-warden**: at the first `m-*` tag after the landing, no `heroes` command in
  `.github`, the hooks, the skills, `tests/harness`, `ROADMAP.md` or `CLAUDE.md` uses
  the `=` form but the landing's own tests.
- **historian**: at M-package-index, no indexed package carries a git tag that opens
  with `-`.

## The decision

Opened as `panel 267`: https://github.com/heroes-lang/heroes/issues/3072 (filed 2026-12-04 at about 06:31).

## Author's verdict

**Pending.** The decision is issue 3072 (`panel 267`), filed 2026-12-04 at about
06:31; its draft is `docs/panel/267-reports/decision-draft.md`. A yes ratifies R1 to R4 and
lets a lane land them and close defect 2575. It does not settle question 2, whether the
amendment of 2026-11-22 reaches a choice where no robustness class is at stake (if it does not,
the conservative route, the refusal's message alone, is the author's to choose), nor question 3,
whether R2's new `fetch` case may widen what panel 235's R19 fixes before the package
manager's second version.

**The author's answers to questions 2 and 3, 2026-12-04 at about 20:51** (the coordinator's questions 3 and 4, put in BIG BANG's session; the author's *3a* and *4a*). Question 2: the amendment of 2026-11-22 reaches this choice too, so R1 stands, `--flag=value` as landed at `2400f76d4`, the conservative route not taken. Question 3: R2's new `fetch` case may land before the package manager's second version, widening what panel 235's R19 fixes by one spelling. R1 to R4 themselves await the author's ratification on issue 3072, which these answers do not give.

**The blind seat sat, 2026-12-04, on the author's *1a*** (with panel 266's, 1.51 dollars of 10 in all, this sitting's five sessions 0.7874; preflight at cost 0, every transcript scanned clean, each `context:` answer *no*). Five readers were handed the round's help lines for `test` and `--only` and a task needing the title `--help is the help` alone, another test titled `help is the help`. **All five first tries were `heroes test args.hero '--only=--help is the help'`**, each running exactly the one test at exit 0 on the round's compiler. **The spec-warden's P1, at least 80% of first tries the two-word form: FALSIFIED, 0 of 5.** **P2, at least 90% of refused tries succeeding at the second: not scorable, no first try refused.** Found by a reader and confirmed by the coordinator: R2's hint prints `--only=<text>` unquoted, so a text with spaces copied as shown fails (defect 3096), and the refusal it then meets counts the extra words as *two* whatever they are, an older defect (3095). Reports `267-reports/llm-ergonomist-1.md` to `-5.md`, briefs `267-briefs/blind/`.

**Ratified by the author's reading, 2026-12-06 at about 03:24** (in BIG BANG's session, after the coordinator listed decisions 3065, 3066 and 3072 as the open ones; the author's words, meant as: *I ratify everything*). A reading, not by delegation. R1 to R4 stand as written, `--flag=value` as landed at `2400f76d4`, the provisional mark lifted from `.claude/rules/cli-surface.md`; questions 2 and 3 stay as the author answered them on 2026-12-04 (*3a* and *4a*). Decision 3072 closes on the commit that carries this paragraph.

## Scored at M-homed-issues' close, measured 2026-12-14

- **spec-warden: falsified as worded, held in substance**, the strict reading taken because a
  prediction is scored on its words. The first `m-*` tag after the landing is `m-compiler-layout`.
  `git grep -E` at that tag of the 32 long flags of `compiler/cli/table.hero` followed by `=`, over
  `.github`, `.claude/hooks`, `.claude/skills`, `tests/harness`, `ROADMAP.md` and `CLAUDE.md`: eleven
  lines in `tests/harness/suite_surface.hero`, three in `tests/harness/surface_values.hero`, one in
  `.claude/hooks/test_hooks.py` (a `python3` line, not `heroes`); `.github`, the skills, `ROADMAP.md`
  and `CLAUDE.md` none. Of `suite_surface`'s, eight are `row(name:` rows, and `git blame` at the tag
  gives four to the landing, `2400f76d4`, one to defect 3095's repair (`ae314618d`) and three to
  defect 3102's (`044b1309c`): four uses that are not *the landing's own tests*. Every use is in the
  CLI's own surface tests, and the four are repairs of the same form found by this sitting's blind
  reading.
