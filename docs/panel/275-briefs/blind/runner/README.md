# Panel 275's blind runner

Panel 274's runner (`docs/panel/274-briefs/blind/runner/`), adapted to this sitting's design
(`../../llm-ergonomist.md`) and the coordinator's brief of 2026-12-21. Prepared without starting any
`claude` process, paid or free: the preflight is the coordinator's to run. Every command below is run
from this folder, `docs/panel/275-briefs/blind/runner/` in the lane `.claude/worktrees/panel-275/`.

## What stands now (read 2026-12-21 10:59:54 CET)

- `arms/S.spec.md`, arm S: `git -C /Users/joseph/Temp/heroes/heroes-lang show be08d4de6:spec/heroes-spec.md`,
  made by `bash tools/make_arm.sh S` at 10:48:23 CET; 526 lines, blob `ffb75d2a5...`, sha256
  `9b8e50ff...62239` (`arms/S.source`). It is the same bytes as panel 274's `inputs/spec.md`.
  No other arm is made: which arms run is the coordinator's decision.
- The area, `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/275-blind/` (`area.txt`), made by
  `bash tools/make_area.sh` (its `.git` reads 10:52:31): the top of an empty git repository of its own,
  `.gitignore` of `*`, local user `reader` <reader@invalid>, no commit, no worktree; it holds `s/preflight/`
  (arm S, task1's files), and `homes/`, `tmps/`, `out/` for it. `key.txt` holds the one line
  `preflight S task1 0`; `inputs.sha256` the six task files' sha256, each checked tracked and unchanged at
  the lane's HEAD.
- `python3 -I tools/check_area.py` reads `0 faults` (1 folder, 1 arm, 8 texts sessions read, 51 names).

## The three diffs against arm S (checked 10:48:28 CET, nothing written)

`bash tools/make_arm.sh --check <arm> ../../../275-reports/spec-warden-<arm>.diff`, each exit 0:

| diff | its sha256 as checked | preimage | git apply | hunks at their stated lines | result sha256 | against S |
|---|---|---|---|---|---|---|
| A | `033e83bf...9eae9` | `ffb75d2a5`, S's | applies | 4 of 4 | `a306b5cd...451e5` | +10 -3, 533 lines |
| E | `7fb8da3a...d737d` | `ffb75d2a5`, S's | applies | 2 of 2 | `703d0a54...6ad9a` | +2 -2, 526 lines |
| K | `e81379b2...18e6a1` | `ffb75d2a5`, S's | applies | 2 of 2 | `4cc19090...4cc4e` | +2 -2, 526 lines |

All three apply cleanly. E and K share their first hunk and give different bytes. None of their added
lines holds a name of `names.txt` (grep of each `+` line, 0 hits each). `spec-warden-A.diff` was last
written at 10:38, after E and K (09:54): a diff edited after this check is checked again by the
command that makes the arm, which records the sha256 it applied in `arms/<arm>.source`.

## How to run the preflight (free)

```
bash run.sh --preflight-only
```

One session in `s/preflight/` with the real prompt and every flag, its key `refused-by-design-this-is-no-key`.
It must cost 0, leave no file naming its session id outside the area (under `/private/tmp/claude-501`, the
system's temporary folder, `/private/tmp` and `~/.claude`), and its transcript must read clean by
`tools/scan.py` (the prompt alone, a git status naming `reader` and no commit, no `CLAUDE.md` or memory, no
name of `names.txt`). Where it holds, the runner writes `preflight.result`: first line `clean`, then the
session id, the cost, the scan line, the `claude --version` it ran with and the time. Where it does not, no
`preflight.result` is written and the runner exits 2 saying which question failed.

Started again, `--preflight-only` asks the same of the preflight already run and runs nothing new. To run a
fresh one (for example because `claude --version` changed, which the paid run refuses), use
`bash run.sh --preflight-again`: it moves the earlier preflight's `out/`, `homes/`, `tmps/` and
`preflight.result` to the area's `old-preflights/<stamp>/` (nothing is deleted) and runs it again.

## How to add arms

Once the seats have reported, for each route that gets an arm:

```
bash tools/make_arm.sh --check A ../../../275-reports/spec-warden-A.diff   # writes nothing
bash tools/make_arm.sh A ../../../275-reports/spec-warden-A.diff           # writes arms/A.spec.md, A.diff, A.source
```

**Every file `arms/<arm>.spec.md` is an arm that runs, and nothing else is.** A diff is applied only if it
names `spec/heroes-spec.md` alone, its `index` line names arm S's own blob, `git apply` takes it in a temporary
copy outside any repository, `tools/apply_exact.py` takes every hunk at exactly its stated line (no offset, no
fuzz; `git apply` alone accepted a header moved by two lines in the self-test), the two results are the same
bytes, and the result differs from every arm already made; otherwise it prints `FAILS: ...` and exits 1. The
diff is copied to `arms/<arm>.diff`, so the arm's source is frozen beside it.

Then the folders, once and for all arms together:

```
bash tools/make_sessions.sh --dry-run                    # the plan, its size and estimate; makes nothing
bash tools/make_sessions.sh                              # REPLICATES=12 and SEED=2751 by default
```

Every arm times both tasks times `REPLICATES` (a variable, default 12): 48 sessions for two arms, 72 for
three. Task 1's folders hold `brief.md`, `spec.md` (the arm's), `task.md`, `counter.h`; task 2's hold
`brief.md`, `spec.md`, `task.md`, `cell.h`, `main.hero` (`tasks.txt`). The list is shuffled by
`random.Random(SEED)` and each folder named by eight hex digits from the same generator, so no folder name
carries its arm, its task or its place. `key.txt` (`<folder> <arm> <task> <replicate>`), `order.txt` (the run
order) and `plan.txt` (seed, replicates, each arm's sha256, the Python that drew them) stand here, never under
the area. Once the folders exist the arms are frozen: `check_area.py` refuses an `arms/` that no longer
matches `key.txt`. The hashes `blind/arms.md` owes are in `plan.txt` and in each `arms/<arm>.source`.

## How to start the paid run

```
bash run.sh
```

It refuses, paying nothing, unless: `preflight.result` exists, reads `clean` and names the `claude --version`
this run finds; `order.txt` exists; `check_area.py` reads 0 faults; the preflight still holds (cost 0, no
file outside, clean scan); and `../../../275-reports/spec-warden.md` holds the line
`## Predictions registered before the blind reading` exactly once, with text under it. It then copies that
section's text to `warden-predictions-at-<stamp>.md` and the whole report to `warden-at-<stamp>.md`, logging
the time and both sha256, and refuses if the section differs from the first copy it ever made (predictions
edited after the reading began). Only then does it read the key from the trunk's `.env`, printing its length
alone.

Each session: `claude-opus-5-5`, `--max-budget-usd 1.00`, a 900 s limit. Before each session it sums
`total_cost_usd` over every `run.json` (`tools/spent.py`, an empty one counting the cap) and **stops before
starting a session once the sum has reached 45.00 USD**, saying so (`STOP_AT`); it also stops before any
session whose cap plus 0.25 would take the sum past 50.00 USD, the author's yes of 2026-12-21 (`AUTHORISED`).
After the first paid session `tools/proven.py` must find a session that ran `claude-opus-5-5` alone and
counts, or the runner stops. After every session the three questions are asked again and the first that
fails stops the runner. Started again, it re-asks them of every session already run and runs only the
sessions not yet run.

**Concurrency: one session at a time, never two**, exactly as panel 274's. At 274's pace, 32 sessions from
02:14:28 to 02:54:24, about 75 s a session, so about 60 minutes for 48 and 90 for 72 (an inference from its
`run.log`, unrun here); a long run is started in the background and holds the machine awake (`pmset -g
assertions`, `.claude/rules/verification.md`, section A long run holds the machine awake).

After the run: `bash tools/collect.sh` lists every paid folder in run order (arm, task, replicate,
`subtype`, `is_error`, `terminal_reason`, `counts` or not, cost, models, the `context` line of its answer) and,
for task 1, extracts the answer's fenced program (a fenced block holding a line opening `function main`) into
the area's `scoring/<folder>/main.hero` beside a copy of `counter.h`, further ones as `main-2.hero`...; an
answer with none is said, `no fenced program`. It runs no compiler. The count of `context` lines opening
`yes` it prints is a heuristic: every `context` line is read.

## Where everything lands

| what | where |
|---|---|
| the arms and their provenance | `arms/<arm>.spec.md`, `.source`, `.diff` |
| the key, the order, the plan | `key.txt`, `order.txt`, `plan.txt` (here, never under the area) |
| the preflight's verdict | `preflight.result` |
| every line the runner logs | `run.log` |
| the spec-warden's predictions as copied | `warden-predictions-at-<stamp>.md`, `warden-at-<stamp>.md` |
| the table of `collect.sh` | `collect.tsv` |
| each session's folder, its HOME, TMPDIR | the area's `s/<folder>/`, `homes/<folder>/`, `tmps/<folder>/` |
| each session's `run.json`, `run.err`, `answer.md`, `report-run.md` | the area's `out/<folder>/`, copied at once to `../../../275-reports/blind-runs/<folder>/` |
| task 1's extracted programs | the area's `scoring/<folder>/` (outside the lane, so no session's program becomes a `.hero` file of a git tree that hooks and suites judge) |
| earlier preflights | the area's `old-preflights/<stamp>/` |

## What changed from panel 274's runner, and what was kept

`diff-from-274.txt` holds `diff -u` of every file the two runners share. Kept byte for byte:
`tools/scan.py` and `tools/proven.py` (`cmp`); in `run.sh`, the lock and `cleanup()`, `session()`,
`session_id()`, `left_outside()` and `holds()` (274's lines 70 to 90 and 99 to 180), the re-asking of sessions
already run and the reading of the key from `.env`; the prompt, every flag of the `claude -p` line,
`SESSION_LIMIT` 900, the refused key's text, `names.txt`'s general names.

Changed:
- **arms as files**: `arms/<arm>.spec.md` replaces `arms.txt` and 274's in-script making of `inputs/`; new
  `tools/make_arm.sh` and `tools/apply_exact.py`;
- **two tasks**, one a session (`tasks.txt`), `REPLICATES` a variable (default 12) and a seeded plan
  (`tools/plan.py`); **opaque folder names**, eight hex digits, where 274's were `r01`...`r32` in run order;
  `key.txt` gains the task and the replicate;
- the area and the preflight are made first (`tools/make_area.sh`), the paid folders later
  (`tools/make_sessions.sh`), both through `tools/make_folder.sh`, 274's `make_one()`;
- **the budget**: one cap, 1.00, where 274 had 0.80 and 1.50 by arm; 274 stopped where spent + cap + 0.25
  would pass 30.00; this one stops once spent reaches 45.00, and also where spent + 1.00 + 0.25 would pass
  50.00; `tools/spent.py` reads the cap from `run.sh`'s `CAP=` line;
- **the preflight is a separate, read step**: `bash run.sh` no longer runs it; it refuses without
  `preflight.result` (new), or where `claude --version` changed since; `--preflight-again` is new;
- **the predictions**: the heading is `## Predictions registered before the blind reading`, which must stand
  once; the section's text is copied and hashed beside the whole report, and a changed section refuses;
- `tools/check_area.py` asks the arms' hashes, arm S against `be08d4de6`, the task files against
  `inputs.sha256`, `key.txt`'s shape and balance (every arm times every task, replicates 1..R), opaque names,
  the names against every arm made, and `run.sh`'s cap and ceilings;
- `tools/after.py` copies into `275-reports/blind-runs/`; `names.txt` carries this sitting's names;
- `tools/collect.sh` and `tools/collect.py` are new.

## Verified here, and what is unrun

Run here: `bash -n` on `run.sh` and every `tools/*.sh`, all pass; `python3 -I -m py_compile` on every
`tools/*.py`, all pass; `shellcheck` is not installed, so it printed nothing. A self-test in a throwaway copy
under the area (`.selftest/`, removed at 10:59) put a STUB named `claude` on `PATH`, no real CLI and no API
call, and exercised: `make_arm.sh`'s write path and its refusals of an altered context line, a wrong
preimage, a hunk header moved by two lines and a two-file diff; `make_area.sh`; `make_sessions.sh` at
`REPLICATES=6` with arms S and E (24 folders, 0 faults); the paid run's refusal without `preflight.result`;
`--preflight-only` writing `preflight.result`; the refusal without the heading; a paid run at 4.00 USD a stub
session stopping before the thirteenth at 48.00 spent; the refusal of edited predictions; a restart re-asking
the twelve sessions run; the refusal of a changed `claude --version` and `--preflight-again`; `--max-budget-usd`
receiving `1.00`; `collect.sh` on stub answers (a three- and a four-backtick fence, a heading-style `context`,
no program); `check_area.py` catching a tampered `task.md` and a name inside the spec.

Unrun, because only a real session answers them:
- whether this machine's `claude` today accepts every flag of the `claude -p` line (`--bare`, `--restricted`,
  `--safe-mode`, ...) and serves `claude-opus-5-5`: unrun; the preflight answers the first, the first paid
  session the second (274 ran on `claude 2.1.352`);
- whether the preflight costs 0, leaves nothing outside the area and reads clean with this sitting's names and
  area: unrun;
- whether the CLI still renders a git status naming `reader` and no commit for these folders: unrun;
- whether a session writes `report.md` (none of 274's 32 did; the answer came from `result`): unrun;
- what a session costs under a 1.00 cap, so the total: an inference from 274's mean, 7.599924 USD over 32
  sessions, about 11.40 USD for 48 and 17.10 for 72; unrun;
- `collect.py`'s reading of real answers (their fences, their `context` line): tested on stub answers only;
- whether `records` and `unseen` accept `arms/*.spec.md`, a copy of the spec, and these files if they are
  committed under `docs/panel/`: unrun.

One discrepancy for the coordinator: `../../llm-ergonomist.md` asks the author for a ceiling of 20 USD; this
runner applies the brief of 2026-12-21, a yes for up to 50 USD and a stop at 45. Either figure is one line,
`STOP_AT` and `AUTHORISED` in `run.sh`, which `check_area.py` also holds, so a change is made in both.
