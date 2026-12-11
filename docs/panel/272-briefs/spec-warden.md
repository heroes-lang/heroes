# Panel 272, spec-warden (read `00-shared.md` first)

Your copy: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-spec-warden/` (00-shared.md
§ Rules says how to make it and your compiler). Your ceiling is the indicator (design.md §1.2, the
spec's budget §1.6) and Principle 0's burden of proof; you veto on a budget breach. Since 2026-11-22
CLAUDE.md § Precedence says the most robust solution wins, a new form included, at the cost of the
spec's size, and the ceiling is raised to fit. Your report:
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-272/docs/panel/272-reports/spec-warden.md`,
written as you go. Never print a credential.

## The count, measured for this brief

`./heroes measure spec/heroes-spec.md` in the sitting's worktree (`panel-272`, its compiler copied from
`.claude/worktrees/round-274/heroes`, `sources 0d8e35f037428249`), 2026-12-11 at 00:40:38, its
`spread` line left out:

```
  claude-legacy     10879   (64995 ranks)
  cl100k_base       11066   (100256 ranks)
  maximum           11066   a lower bound, not the reader's tokeniser
  real              14553   claude-opus-5, 2026-12-08 — the binding number
Headroom: 1831 against the 16384 ceiling — but the FFI floor mortgages 60 of it (panel 030 R3),
so what is measured against the ceiling is 14613 and the check goes red at 16384.
```

The candidate sentence of 00-shared.md, inserted after *`...holds a group saying `layer`.`* in § 13
(`spec/heroes-spec.md:411`), is the blind area's `spec-B.md`
(`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-blind/inputs/spec-B.md`, sha256
`8b22c4ceb48e36f936e94c8b481643d29e4b228a2633ffda9c83b0da519e0c38`): **11,097** vendored maximum
(`./heroes measure` of that file: claude-legacy 10,910, cl100k_base 11,097), **+31**. Its real count on
this spec is **unmeasured**: yours. **The same sentence was measured once, at panel 266**, as your seat's
*c0* there: **+36 real, measured** (14,517 to 14,553, digest `5c4b46a857bca2ef`, taken 2026-12-04) and +31
vendored (11,041 to 11,072), on panel 266's spec (`docs/panel/266-reports/spec-warden.md:44`); that
reading is of another spec, carried, and stands beside yours rather than in its place.

## Your work

1. **Re-measure** in your copy, with your stage 3, `./heroes`, its `--version` reading `sources
   0d8e35f037428249` (00-shared.md § Rules; never the seed's compiler alone): `./heroes measure
   spec/heroes-spec.md`, and the real count with
   `--refresh`, **from your copy's root and with the path literally `spec/heroes-spec.md`**
   (`compiler/measure/pinned.hero:106-110` refuses any other path), the key from the trunk's `.env`
   read in a subshell and never printed: `( set -a; . /Users/joseph/Temp/heroes/heroes-lang/.env;
   set +a; ./heroes measure spec/heroes-spec.md --refresh )`. **Your paid runs, named here**: the
   token-count requests `--refresh` makes, one for today's spec and one for each wording you price (the
   candidate, and at most three of your own), each with your copy's `spec/heroes-spec.md` replaced for
   the count and restored after (`git -C <copy> diff --stat` empty at the end). No model session.
2. **Must the specification state it?** Whether which programs build on a machine where a member does
   not compile is the language's or the implementation's; what a reader of § 13 expects today, quoting
   its lines; panel 266's R3 kept the spec byte-equal and you then objected to any § 13 sentence (panel
   266's file, verdict table, line 45): say what has changed, if anything, now that a program's outcome
   would differ by the functions it calls. Price the wording each route would need: the candidate, a
   byte-equal spec, and yours.
3. **The diagnostic's class** (design.md §4.17): the refusal at a link that needs a left-out member,
   exit 2 as the machine's or exit 1 at the group; a new code or `ffi_layer_unbuilt`'s
   (`compiler/check/layer_header.hero`'s `UNBUILT`, used at `compiler/cli/layer_link.hero:160`).
4. **The blind reading, before it runs.** The llm-ergonomist's paid run is prepared in
   `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-blind/` and not started. Read its
   `inputs/` (task 1: `task1-A.md`, `build-output-A.txt`, the program `printers.hero`; its variant B is
   the built route's output, PENDING until the compiler-engineer makes it; task 2: `task2.md`,
   `clock.hero`, `printers.hero`, `spec-A.md` against `spec-B.md`) and its brief. **Register your
   predictions first**, under the heading `## The prediction for the blind reading, registered first`
   in your report, exactly so spelled: the runner refuses to start without it, and copies and hashes
   your report as it starts. For each task and variant (four readers each): the share answering
   `change: none` (task 1), the share answering `clock: builds`, `stops` and `unstated` (task 2), and
   what would falsify each.
5. Verdict, conditions, one falsifiable prediction with its milestone.
