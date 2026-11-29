# Panel 264, the spec-warden's brief

Read `00-shared.md` beside this file first, whole, then `docs/panel/264-reports/critic-briefs.md` whole; both bind you.
Your seat's charter: `.claude/agents/spec-warden.md`. Repaired 2026-11-28 from 18:51 on the critic's first reading.

1. **Q1, which text**: `main`'s § 13 holds panel 257's sentence; panel 262's R1 is ratified and lands from lane-land262's
   uncommitted step 215a (read only: `diff <(git show main:spec/heroes-spec.md)
   .claude/worktrees/lane-land262/spec/heroes-spec.md`), its adopted text `docs/panel/262-reports/synthesis/spec-adopted.txt`.
   Say which text 264 amends, and in which order R1 and the route land (both wait on lane bpp-land).
2. **For each route** the compiler-engineer builds ((a), (b), R-d, R-d with (a)): **does any word of R1 move**, and if so
   the diff against R1's adopted text, `spec-<route>.diff` beside your report. A route that refuses no program R1 says may
   run, and runs none R1 says may abort, needs no word: say so when the runs show it. Merging beats appending
   (`.claude/rules/spec-shape.md`).
3. **Price each diff on the real instrument**: apply it in your own copy, `heroes measure spec/heroes-spec.md --refresh`
   with `.env` sourced from the trunk's root (print `${#ANTHROPIC_API_KEY}`, never the key), and revert; the vendored count
   beside it, against design.md §1.6's budget (by grep). The most robust route wins over the budget (CLAUDE.md § Precedence,
   the author's amendment of 2026-11-22): say the cost, never a veto on it alone.
4. **Whether each text is true**: held against the compiler-engineer's runs; a shape a text names that the runtime does not
   refuse is a false sentence. Say which words a reader could take two ways, and whether R-d's abort *after* the function
   ran is a thing R1's *may abort* covers as written.

Write `docs/panel/264-reports/spec-warden.md` as you go.
