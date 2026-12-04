# Panel 266, spec-warden (read 00-shared.md first; rewritten 21:20 after the critic's first pass)

Your ceiling is the indicator (design.md §1.2, the spec's budget §1.6) and
Principle 0's burden of proof; you veto on a budget breach. Since 2026-11-22
CLAUDE.md § Precedence says the most robust solution wins, a new form
included, at the cost of the spec's size, and the ceiling is raised to fit.

1. Re-measure the spec: `./heroes measure spec/heroes-spec.md` (the shared
   brief read 11,041 vendored, 14,517 real).
2. Price a sentence for § 13, in your copy `.claude/worktrees/p266-spec-warden/`,
   **from that worktree's root and with the path literally
   `spec/heroes-spec.md`** (`measure --refresh` refuses any other path,
   `compiler/measure/pinned.hero:106-110`): vendored with `./heroes measure
   spec/heroes-spec.md`, real with `--refresh` (one count; the key from the
   trunk's `.env`, read in a subshell and never printed). Candidates: the shared
   brief's first version, *A member of the layer that does not compile where a
   program is built stops only a build whose link needs it, which is told the
   member and why.*, and the wording each route (b), (c), (e) would need; your
   own where you would word it otherwise.
3. Must the specification state it? Whether which programs build where a
   member does not compile is the language's or the implementation's; what a
   reader of § 13 expects today; with the spec's own lines.
4. Verdict, conditions, one prediction about the blind reader's answer
   (registered before it runs, if the author pays for that seat).
