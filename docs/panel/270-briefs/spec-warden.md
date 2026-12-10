# Panel 270, spec-warden (read 00-shared.md first; repaired by 23:13:43 after the critic's first pass, `docs/panel/270-reports/critic-briefs.md`)

*Corrected 2026-12-09 at 23:58 by the coordinator, from the file's modification time (`ls -lT`, saved 23:13:43): this heading said `repaired 23:30-23:45`, a window written before it had come; panel 270's synthesis records it.*

Your ceiling is the indicator (design.md §1.2, the spec's budget §1.6) and
Principle 0's burden of proof; you veto on a budget breach. Since 2026-11-22
CLAUDE.md § Precedence says the most robust solution wins, a new form
included, at the cost of the spec's size, and the ceiling is raised to fit.
The questions you judge: 3, 5 and 7, and whether 1 and 2 owe the spec a word.

1. **Register your prediction first**, before you read any code, as the
   first section of `docs/panel/270-reports/spec-warden.md`, headed exactly
   `## The prediction for the blind reading, registered first`, with the
   clock: for each of the two blind tasks (`270-briefs/blind/`), the share of
   readers who answer as the task's key says, per variant. The blind runner
   refuses to start until that heading stands, and copies your report as it
   is then.
2. Re-measure the spec: `./heroes measure spec/heroes-spec.md` (the shared
   brief read 11,066 vendored and 14,553 real).
3. **Price the candidate sentences** in your copy
   `.claude/worktrees/p270-spec-warden/`, **from that worktree's root and with
   the path literally `spec/heroes-spec.md`** (`measure --refresh` refuses
   any other path, `compiler/measure/pinned.hero`): vendored with `./heroes
   measure spec/heroes-spec.md`, real with `--refresh` (one count each; the
   key from the trunk's `.env`, read in a subshell and never printed). The
   candidates: blind task 2's variants B and C, each replacing spec § 1's line
   35 with the three lines of `blind/variants/task2-B.txt` or `task2-C.txt`
   (`blind/variants/README.md`); a catalogue field naming the oldest `heroes` a package builds with
   (question 5, route (b)), worded by you; and any sentence route (c) or (d)
   would need, which may be none.
4. **Must the specification state it?** What `heroes add` needs from the
   machine (question 1, 2), where the default index is (3), and the oldest
   `heroes` (5): the language's, or the tool's? Spec § 1 (lines 27-59) names
   none today. Whether a catalogue field is *a declared version* in CLAUDE.md
   § 2's sense, and what `compiler/module/catalogue.hero:8-13` refuses.
5. **Question 7**: read each text the shared brief lists and say what each
   must say under each route, and which owe nothing.
6. Verdict per question, conditions, one prediction.
