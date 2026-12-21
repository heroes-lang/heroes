# Panel 274, spec-warden (read `00-shared.md` first)

Your ceiling is the indicator (design.md §1.2), the spec's budget (§1.6) and Principle 0's burden of proof,
each reached by grep today; you veto a measured breach. Since 2026-11-22 neither veto holds against the most
robust resolution (CLAUDE.md § Precedence): there you report its cost, measured, and the ceiling is raised
to fit. Your copy is **`.claude/worktrees/274-spec-warden/`** (00-shared § 8: made by the coordinator, or by
you with `git worktree add --detach`, then `rm -rf build`; build from the seed in it, three stages, and judge
with the one reading `sources 7054be7c6f54261f`; never build in the repository; never print a credential).
Your report: `.claude/worktrees/panel-274/docs/panel/274-reports/spec-warden.md`, written as you go.

## 1. Register your predictions first, before you read any code

As the first section of your report. **Its heading line is exactly this string and nothing else on the
line**:

    ## The prediction for the blind reading, registered first

and **the clock is the first line under it**, as `date` prints it (the critic's F10: panel 267's warden
put the clock inside the heading line, and a runner grepping the bare line with `grep -q -x -F` then
refuses to start; this sitting's runner greps exactly the line above, `blind/runner/run.sh`). Then, for
each arm of the blind reading (`README-coordinator.md` § The blind seat, and its scoring key there), the
share of sessions you expect to meet each key, per variant. **The runner refuses to start until that line
stands**, and copies your report as it is then into `docs/panel/274-reports/blind-runs/`, with its sha256.

**What an arm can resolve** (the critic's F13, a two-sided Fisher exact test computed with `python3 -I`):
10 sessions against 10 on one key, 10/10 against 5/10 reads p = 0.033, 10/10 against 6/10 0.087, 9/10
against 4/10 0.057, 8/10 against 3/10 0.070. So arms S-X and S-Y tell apart a gap of about five sessions
in ten on one key and nothing smaller, arm B's six sessions and arm V's four less. Register your shares at
that resolution: a predicted gap of two sessions in ten is one no outcome of this reading can confirm or
refute, and its scoring says so.

## 2. The spec's count, measured by the coordinator at `6ba5b3d4f` and to be measured again by you

`./build/heroes-stage3 measure spec/heroes-spec.md` in the coordinator's worktree, the compiler's
`--version` reading `sources 7054be7c6f54261f`, the tree's key by `.claude/hooks/provenance.py`'s
`tree_sources`:

| document | `claude-legacy` | `cl100k_base` | maximum (vendored) | real |
|---|---|---|---|---|
| the spec as it is | 11,015 | 11,206 | 11,206 | **14,739**, `claude-opus-5`, pinned 2026-12-12 (`compiler/measure/pinned.hero:55-64`, digest `60b28ee16d31111c`) |
| shape A written in (00-shared § 1) | 11,252 | 11,444 | 11,444, **+238** | unrun |
| shape C written in (base64) | 11,204 | 11,407 | 11,407, **+201** | unrun |

The vendored deltas are **lower bounds**, never the price (`.claude/rules/spec-shape.md` § How a change to
the document is made). The ceiling is 16,384 (design.md §1.6, `grep -n 16384 docs/design.md`, line 257);
`measure` printed a headroom of 1,645. The variants' exact lines are in `README-coordinator.md` § The blind seat, *The inputs*, and § Shape C; 064's own example values priced A at +240 and C at +189 (read, not re-run); that the difference
from this sitting's comes from the example digests being other strings is an inference, unrun.

**The paid half, yours, inside the sitting's budget** (`README-coordinator.md` § The budget): the real
count of each variant, **in your copy, from its root, with the path literally `spec/heroes-spec.md`**
(`measure --refresh` refuses every other path), the variant applied, one `--refresh` each for the spec as
it is, shape A and shape C, then the file restored and `git diff --stat` empty; the key from the trunk's
`.env` read in a subshell, its length alone printed. **Each `--refresh` makes three requests**, two probes
and the document (`compiler/cli/refresh.hero:185-236`, read in this repair), so three to five runs are
nine to fifteen requests (the critic's F19); panel 235's warden recorded 27 requests over nine runs, three
a run, at about 0.40 USD by its own reckoning, no bill read (`grep -n count_tokens docs/panel/235-*.md`).
**Whether they bill**: Anthropic's token-counting page, § Pricing and rate limits, reads *"Token counting
is free to use but subject to requests per minute rate limits"*
(https://platform.claude.com/docs/en/build-with-claude/token-counting, read 2026-12-21 in this repair); a
bill is not read, so your report says what the page says and that no invoice was read.

## 3. What you judge

1. **Q4, the shape.** A, B, C, D or E (00-shared § 4), priced real, and what each costs a reader: the
   length of one sum (064: today 71 characters, A 209, C 145; recount them), and whether a reader writes
   one by hand at all, which spec § 1 already answers with *"`heroes add json` writes that entry"*. Why
   panel 235 chose hexadecimal over base64 (its R6) is a question 064 found no record of: grep for it.
2. **Panel 270's prediction, M-delivered-toolchain's acceptance item 9**: *"spec § 1 at most +20 real tokens
   over 14,553 for everything the milestone delivers"*. **14,553 is the whole document's real count as
   pinned on 2026-12-08, never § 1's alone** (the critic's F3, re-run in this repair): `git show
   <c>:compiler/measure/pinned.hero` reads `SPEC_REAL_TOKENS` 14553 at `548f8385d~1`, then 14641
   (`548f8385d`), 14677 (`2a093e155`), 14769 (`c6021a1e7`), 14739 (`5d240d2d2`), the last four
   M-homed-issues commits of 2026-12-12 (`git log --since=2026-12-08 -- compiler/measure/pinned.hero`), and
   panel 270's table names its instrument as *"`heroes measure spec/heroes-spec.md --refresh` at the closing
   commit"*, a whole-document count (`grep -n 14,553 docs/panel/270-*.md`, line 418). So the live readings
   are two: **(a)** the whole document at the milestone's close at most 14,573, already false today by 166
   (`python3 -I -c 'print(14739-14573)'`), moved by other milestones' sentences before this sitting adds a
   token; **(b)** the milestone's own delta at most +20, which shape A's +238 vendored, a lower bound,
   exceeds, and so does shape C's +201. Say which reading the prediction meant, read from panel 270's own
   words, how far each shape breaks it on your real counts, and what the record owes: a prediction is
   scored, never re-worded.
3. **Must the specification state any of Q1b, Q3, Q7 or Q8?** That the index is signed; a key for an index
   a catalogue's `index` line names (a field would move § 1; *"and nothing else"*, the catalogue holding its
   listed fields alone, is `.claude/rules/cli-surface.md`'s words, lines 103 to 107, citing spec § 1, and
   **not the spec's**: `grep -n -i 'nothing else' spec/heroes-spec.md` matches lines 186, 351 and 482, none
   about the catalogue, the critic's F18 re-run in this repair); the client's kept head if it lived in the
   catalogue; whether the spec names the verb that publishes (Q1b; today it names `heroes add`, `heroes doc`
   and `heroes test`, and neither `check` nor `build`, `grep -n -o -E 'heroes [a-z]+' spec/heroes-spec.md`);
   and, for 974, when clang checks an `extern` (spec § 13 says *"clang checks every result type, constant
   and record field against that header"* and names no verb). **The spec never names the package index
   today**: `grep -n -i -w index spec/heroes-spec.md` matches lines 362, 367 and 393, each an array's index.
   So a sentence saying *"the index is signed"* brings the index into the specification for the first time,
   and its price includes defining the word, not only the clause. Each: the language's, or the tool's.
4. **Principle 0 and the payment rule**: whether the compiler needs a two-hash `sum` or it serves the
   thesis, or it is rank 3's robustness, which wins over both since 2026-11-22; the named removal or the
   registered prediction design.md §1.6 asks of the addition.

## What you return

Your seat's structure (`.claude/agents/spec-warden.md`), every count marked measured or a lower bound, then
`## Custody` if you have a view, then `## Commands`.
