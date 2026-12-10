# Panel 270, llm-ergonomist (the blind seat): how it is run (repaired by 23:13:43 after the critic's first pass)

*Corrected 2026-12-09 at 23:58 by the coordinator, from the file's modification time (`ls -lT`, saved 23:13:43): this heading said `repaired 23:45`, a window written before it had come; panel 270's synthesis records it.*

The seat is never a subagent (`.claude/skills/panel/SKILL.md` step 2, the
author's instructions of 2026-09-30 and 2026-11-19). Each reading is one
`claude -p` session in a folder of its own under
`.claude/worktrees/p270-blind/s/<label>/`, the top of an empty git repository
of its own, run by panel 266's runner (`docs/panel/266-briefs/blind/runner/`,
itself panel 253's) changed only in its inputs, its labels and its budget.
What each reader is given, and nothing else: `brief.md`, `task.md`, `spec.md`
and the task's other files, as `blind/variants/README.md` lists them.

**The questions it reads**, both reader-facing halves of the sitting:

- **Task 1, question 5**: what a model does with today's message when a
  `heroes` older than a package's form meets it (V1b), and with a note naming
  the releases (variant B, hypothetical).
- **Task 2, questions 1 and 7**: whether a model knows what a machine needs
  to fetch a package, with spec § 1 as it is (A), with a sentence naming
  today's programs (B), and with a sentence naming route (d) (C).

**The sessions**, 12 in all, one at a time, in an order the runner shuffles
once and logs: task 1 A ×3, B ×3; task 2 A ×2, B ×2, C ×2. Labels `r01` to
`r12`, the map from label to task and variant kept beside the runner, never
in a reader's folder.

**The budget, a paid run, the author's to approve** (a paid run is one of the
four kinds that stay the author's every time,
`.claude/rules/verification.md` § The batch): at most 0.80 USD a session, the
runner stopping before any session that would take the total past 9.50 USD
(panel 266's figures). Asked of the author at 23:15 on 2026-12-09 (the coordinator's message, 22:15:12Z in the session's transcript; this line said *about 23:45* until the correction above); the
first version of this brief said the approved plan named the seat at up to
3 USD a session, which the plan does not say (the critic's row 91). **Nothing
paid runs before the author's yes.**

**Before it runs**: the free preflight (a refused key, cost 0, a clean scan),
and the spec-warden's registered prediction standing in
`docs/panel/270-reports/spec-warden.md` under its heading, copied and hashed
by the runner as it starts.

**What the synthesis reads**: each `report.md`, copied to
`docs/panel/270-reports/llm-ergonomist-<label>.md` with a header saying how it
was run; the scores against `blind/variants/README.md`'s key, per variant;
each session's `context` answer and the scan's verdict, a `yes` voiding that
reading.
