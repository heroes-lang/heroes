# Panel 272, the llm-ergonomist: PREPARED, NOT RUN

**No session of this seat has run, the free preflight included.** Prepared 2026-12-11 from 00:50 to
00:57 (`date`) at `792b884f2`, for the coordinator, who runs it. The seat is never a subagent: each
reader is a fresh `claude -p` session in a folder of its own, the skill's § 2 and its amendment of
2026-11-19. Its area: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-blind/` (a folder
the seats' copies `272-<seat>/` never touch). The reader-facing brief and tasks are copied beside this
file under `blind/`; the area's files are the ones that run, held to `inputs/` by
`runner/tools/check_area.py`.

## Budget: the author's *6a* of 2026-12-11, at most 20 USD for the whole seat

The paid run of this seat, the sitting's one paid run of model sessions, at most **20 USD in all**, is the
author's *6a* of 2026-12-11, as the coordinator relays it in its brief for the repair of these briefs and
in `.claude/worktrees/blocking-268/panel-prep-brief.md:49`; the author's own words stand in no file this
repair found (00-shared.md § Rules says where it looked). Nothing else authorises a session.

16 paid sessions, `--max-budget-usd 1.00` each (16.00 at most by the caps), and the runner stops before
any session where the spent total plus 1.00 plus a margin of 0.25 would pass a ceiling of 19.00
(`runner/run.sh`: `CAP=1.00`, `MARGIN=0.25`, `CEILING=19.00`). The preflight runs with a key the API
refuses and must cost 0. Panel 266's five sessions of one task cost 0.7251 in all (its file, line 180);
that is a size from another sitting, not this one's.

## What it measures

The reader-facing half of the proposal, which the builders cannot measure:

- **Task 1, the link that needs the left-out member** (`task1-<V>.md`, `printers.hero`, the spec as it
  stands, `build-output.txt`). `printers.hero` (sha256 `f30a9c1f...`, canonical by `heroes fmt`, checks
  and builds and runs at exit 0 on this Mac, run between the clock's 00:46:19 and 00:48:14) binds `hero_time.h` and `hero_printing.h`, each
  `layer`, and asks the list of printers. **Variant A** is today's R2 for it, measured: from a folder
  holding `runtime/`, a copy whose `platform/hero_printing.c` is cut at 65,536 bytes, `HEROES_RUNTIME=runtime
  heroes build printers.hero -o printers` at exit 2, clang stopped at `runtime/platform/hero_printing.c:454`
  (`panel-272/build/p272-prep/out/A-printers.err`, 00:48:14, copied verbatim as `build-output-A.txt`).
  **Variant B** is the built route's output for the same run, **PENDING**: the compiler-engineer's brief
  (item 8) makes it, and `runner/tools/fill.sh check-B <stderr> <status>` writes it into the area. The
  right answer in both: `change: none`; the program is correct and the machine's runtime is not. What is
  read: the share that changes the program in vain (drops the printing call or a `layer`), and what each
  tells the user.
- **Task 2, the spec's sentence** (`task2.md`, `clock.hero`, `printers.hero`, `spec-<V>.md`). On a Mac
  where the printing member does not compile, does `clock.hero`, which never prints, build? **Variant A**
  is the spec at `792b884f2` (sha256 `23a70a8b...`, `cmp` equal to the tree's); **variant B** is the same
  with the proposal's § 13 sentence (sha256 `8b22c4ce...`; `blind/spec-B.diff`). Under the proposal the
  answer is `builds`; today the build stops, run on this `clock.hero` itself (`272-blind/inputs/clock.hero`,
  not the golden clock, whose text differs by `cmp`): from a folder holding a copy of `runtime/` whose
  `hero_printing.c` is cut at 65,536 bytes, `HEROES_RUNTIME=runtime heroes build clock.hero -o clock` exits
  2 (01:15:27, `.claude/worktrees/272-critic-scratch/repair/exits.txt`; 00-shared.md § Today's behaviour),
  and spec A states neither. What is read: the
  shares of `builds`, `stops` and `unstated` per variant, which scores the spec-warden's question 2.

Four readers per task and variant, shuffled once by `runner/tools/make_sessions.sh` (made 00:51:59):
`runner/key.txt` reads `r01 1-B r02 2-B r03 2-A r04 1-B r05 1-B r06 2-A r07 1-A r08 2-B r09 1-B r10 2-B
r11 2-A r12 1-A r13 1-A r14 1-A r15 2-A r16 2-B`; `s/preflight` holds task 2 A.

## The runner, and where it comes from

Panel 270's (`docs/panel/270-reports/evidence.tar.xz`, `p270-blind/runner/`, the newest sitting that
prepared one: its preflight ran twice clean on 2026-12-09 and its paid sessions never ran, its § The
blind seat), itself panel 266's and panel 253's. Changed only in its inputs, labels, budget, the scan's
`NAMES`, and the PENDING inputs: `check_area.py` exits 3 where only `PENDING-FILL` inputs remain, which
`run.sh` admits for `--preflight-only` and for nothing else, and `fill.sh` writes a pending input into
`inputs/` and every session that reads it, refusing a file that names a home folder, `.claude`,
`worktree` or `panel`, or a session already run. Each session: standard input from `/dev/null`; its
folder the top of an empty git repository of its own (`.gitignore` of `*`, user `reader`
<reader@invalid>, no commit); `HOME`, `TMPDIR` and `CLAUDE_CODE_TMPDIR` inside the area; `--bare
--restricted --safe-mode --strict-mcp-config --model claude-opus-5-5`, the tools `Read,Write` alone;
900 s at most. Counted only where `subtype` is `success`, `is_error` false and `terminal_reason`
`completed`. `check_area.py` at 00:51:59: 17 folders, 0 faults, 10 pending (the two B inputs and the
four 1-B sessions' two files each).

## What the coordinator does, in order

1. `cd /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-blind/runner && bash run.sh --preflight-only`:
   free; it must log cost 0 and the scan's `prompt-alone=yes git-status=reader, no commit
   claude-md-or-memory=no prompts=ok names=0`. The scan line goes on with `cwd-path=seen` or `none`,
   which is informational and no fault (`runner/tools/scan.py:16-17`; `run.sh:122-123` matches the line
   above without it); panel 270's two clean preflights read `cwd-path=seen`
   (`docs/panel/270-reports/evidence.tar.xz`, `p270-blind/runner/run-preflight-1.log` and `-2.log`). `claude --version` read 2.1.332 at 00:46; whether it
   accepts `--model claude-opus-5-5` is unread (the preflight's refused key answers before a model), so
   the first paid session's `models=` is the reading.
2. Once the compiler-engineer's route has built: `bash tools/fill.sh check-B <its stderr> <its status>`
   from `runner/` (its files, in its own copy since the critic's first pass:
   `.claude/worktrees/272-compiler-engineer/build/p272-ce/blind-B-printers.err` and `.status`);
   `check_area.py` must then read 0 pending. If the spec-warden words the sentence otherwise, `bash
   tools/fill.sh spec-B <file>`, and this file's hashes are superseded by `runner/fill.log`.
3. Only once `panel-272/docs/panel/272-reports/spec-warden.md` holds `## The prediction for the blind
   reading, registered first`: `bash run.sh`. The paid run is the author's *6a*; nothing else authorises
   a session.
4. Copy each `s/<label>/report.md` (snapshot `out/<label>/report-run.md`) into
   `panel-272/docs/panel/272-reports/llm-ergonomist-<label>.md` with a header saying how it was run, its
   key and its `after.py` line; the synthesis records every `context:` answer.
