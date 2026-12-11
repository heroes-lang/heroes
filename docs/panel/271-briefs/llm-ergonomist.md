# Panel 271, llm-ergonomist (the blind seat): how it is run (written 2026-12-11 between 00:56 and 01:00:34 CET (`date`, `stat`); repaired from 01:20 on the critic's first pass; prepared, NOT run)

The seat is never a subagent (`.claude/skills/panel/SKILL.md` step 2, the author's instructions of 2026-09-30 and
2026-11-19). Each reading is one `claude -p` session in a folder of its own, `.claude/worktrees/271-blind/s/<label>/`,
the top of an empty git repository of its own (`git init`, `.gitignore` `*`, local user `reader` <`reader@invalid`>, no
commit), its `HOME` `homes/<label>/` and its `TMPDIR` and `CLAUDE_CODE_TMPDIR` `tmps/<label>/`, all inside the
repository's root, its standard input `/dev/null`. **Nothing of it has run**: no preflight, no session. The coordinator
runs both, after the author's yes on the budget and after the spec-warden's registered prediction stands.

**The area**, `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/271-blind/` (4.7 MB, `du -sh`):

- `inputs/`: `brief.md` (panel 270's reader brief, byte for byte, which names no project), `task1.md`, `task2.md`,
  `task3.md`, the spec at `792b884f2` as `spec-now.md` (sha256 `23a70a8b...a2d5d`, `cmp` equal to the frozen tree's)
  and its four variants `spec-1B.md`, `spec-1C.md`, `spec-2B.md`, `spec-3B.md` with their diffs under `variants/`,
  and each task's files under `t1/`, `t2/`, `t3/`; task 1 arm C's marked module is `t1/slot-C.hero.txt`, renamed from
  `slot-C.hero` on 2026-12-11 after 01:23 in both this area and `docs/panel/271-briefs/blind/` (`mv`, its sha256
  `8e120602...77c4b3a6` the same before and after), because it is written in the proposed `consumes` syntax and does
  not parse today (`heroes fmt` exit 1, `error[expected_params_close]` at 13:25 and 20:24), so a commit carrying it as
  `.hero` would be refused by the commit guard (`.claude/hooks/staged.py`; panel 186's precedent, six `.hero.txt`
  files under `docs/panel/186-briefs/`, `git ls-files`); every reader of arm C still receives it as
  `slots/slot.hero`, the name its task gives;
- `runner/`: `run.sh`, panel 270's (itself panel 266's, which ran ten paid sessions on 2026-12-04, and panel 253's),
  changed only in its header, its warden's path (`.claude/worktrees/panel-271/docs/panel/271-reports/spec-warden.md`)
  and its budget; panel 270's was preflighted free twice on 2026-12-09 (its `run-preflight-1.log` and `-2.log`, in
  `docs/panel/270-reports/evidence.tar.xz`) and never ran a paid session, so **this runner's paid path last ran at
  panel 266**; `tools/` (`after.py` and `spent.py` unchanged; `scan.py` with this sitting's `NAMES`, none of which
  stands in any input file, checked by a script over `inputs/`; `make_sessions.sh` and `check_area.py` rewritten
  for three tasks, seven arms and task 1's package folder, `check_area.py` walking every file at any depth; both
  name `t1/slot-C.hero.txt` since the rename, `make_sessions.sh:42` and `check_area.py:30`, edited in both copies,
  `bash -n` and a Python parse clean); `key.txt`, which says which arm each label holds, `order.txt`, the labels `r01`
  to `r28` in order (`head`, `wc -l`): what `random.SystemRandom().shuffle` shuffled is the 28 arms onto the labels
  (`tools/make_sessions.sh:8-9` and `:52`), so the run order of arms is shuffled; and `key-answers.md`, the key;
- `s/`, `homes/`, `tmps/`, `out/`: made by `bash tools/make_sessions.sh` at 00:53:02 (`stat` of `runner/key.txt`);
  `python3 -I tools/check_area.py` read **29 folders, 0 faults** then and again at 00:59:09, and 2 faults on a
  `CLAUDE.md` planted in a session's `slots/` folder and removed between (its own test). Its `git status` calls write
  each folder's `.git/` (`stat`: `s/r01/.git` 00:59:10), never a file the reader sees. Run again after the rename,
  from `runner/` (`python3 -I tools/check_area.py`, after 01:23:07 and before 01:27:02 by the `date` readings around
  it) and again at 01:30:50 after the key's repair (`date`): **29 folders, 0 faults** both times; `du -sh` read 4.7M
  at 01:29:18; at 01:30:50, `diff -r` of this area's `inputs/t1/`, `t2/`, `t3/`, `variants/` and `runner/` (but
  `key.txt` and `order.txt`, which stay out of the record's copy) and `cmp` of the four texts against
  `docs/panel/271-briefs/blind/`: equal.

**The three tasks, one session each, never seeing each other** (a copy is in `docs/panel/271-briefs/blind/`):

| task | item | the reader is given | arms | sessions |
|---|---|---|---|---|
| 1 | 2298, compile half | `u1`-`u3.hero`, `heroes.toml`, `slots/slot.hero`, `slots/slot.h` | A today; B (S); C (M), its `slot.hero` marked | 4 + 4 + 4 |
| 2 | 3006 | `c1`-`c3.hero`, `park.h`, `park64.h` (`c1` and `park.h` are panel 263's `q7` and `park.h`, byte for byte) | A today; B the sentence | 5 + 5 |
| 3 | 2358 | `main.hero`, `heroes.toml` (version and sum), `kbd.hero`, `keys.h` | A today; B the clause removed | 3 + 3 |

Task 3 tells the reader *"`heroes fetch` has placed version `1.0.0`"*; the prep placed it by hand where
`compiler/module/placed.hero`'s `keyed` names it (the shared brief). The build checks the sum either way, so the
premise is harmless to the reading; the record names it as a fiction.

**The budget, the author's *6a* of 2026-12-11, at most 20 USD for the whole seat.** Its words, as the coordinator
wrote them down that night at the end of `docs/roadmap/milestones/M-homed-issues.md` on branch `round-274`
(`.claude/worktrees/round-274/`, lines 200-202, uncommitted there at 01:25:55 by `date` and `git status --short`;
meant as): *"the two sittings this row convenes (tasks 2298, 2358 and 3006 together; feature 3094 apart) seat the blind
reader, a paid run of at most 20 USD each"*. So it is the author's yes for this seat's paid run, bounded at 20 USD in
all, and not only its ceiling. `CAP` 0.65 USD a session, the
runner stopping before any session where `spent + CAP + MARGIN` would pass `CEILING` 19.50, `MARGIN` 0.25 (panel
266's: a session overruns its cap by at most one turn); all 28 fit at the cap, 28 x 0.65 + 0.25 = 18.45. Panels 266
and 267's sessions over a spec of 40,336 characters cost 0.135 to 0.188 USD at 6 or 7 turns (`grep` of their ten
reports); panel 263's, nine programs a session, 0.48 to 0.68. These tasks hold three programs, so the cap is a bound
and not an estimate; what they cost is unrun.

**Before any paid session, the coordinator**:

1. reads `claude --version` (2.1.332 at 00:46; panel 270's runs logged 2.1.326) and runs **the free preflight**,
   `bash run.sh --preflight-only` from `runner/`: one session in `s/preflight/` (task 3 A's files) with every flag
   and a key the API refuses, which must cost 0, leave no file naming its id under `/private/tmp/claude-501/`, and
   read `prompt-alone=yes git-status=reader, no commit claude-md-or-memory=no prompts=ok names=0` by `tools/scan.py`;
2. confirms the spec-warden's heading, `## The prediction for the blind reading, registered first`, stands in its
   report; the runner refuses to start without it and copies and hashes the report as it starts;
3. holds the author's yes for the paid run, *6a* above, a paid run being one of the four kinds that stay the
   author's every time (`.claude/rules/verification.md` § The batch); a run past 20 USD in all, or a second paid run,
   asks the author again;
4. after the first paid session, **reads its transcript for whether line 438 of `spec.md` reached the reader whole**:
   lines 393 and 438 are the spec's two longest, 3,288 and 3,265 characters (`awk 'length > 1500'`), task 2 rests on
   438, and panel 266 recorded its longest line read whole in one `Read` (its report `llm-ergonomist-1.md`); a cut
   line voids task 2's readings until re-run.

**What each reader answers** is in its task; the report's structure is `brief.md`'s (`answer`, `verdict`,
`choice_points`, `argument`, `prediction`, `condition`, `context`). Sessions have been offered `Read` alone at panels
262, 264, 266 and 267, so a report is the session's final answer in `run.json` (266's record,
`llm-ergonomist-1.md:14-15`: the command passed `--tools "Read,Write"`, the session was offered `Read` alone; this
runner passes the same, `run.sh:67`). Each task tells its reader *"no tool but Read and Write"*, which is then not
what it gets; `brief.md` covers it (*"If you cannot write `report.md`, give the whole report as your final answer
instead"*), and the readers' texts are left as panel 270's and the prep's were written. **Graded** against `key-answers.md`
by panel 263's three grades (build-right, text-right, wrong), with two answers counted apart and graded once the
sitting rules: task 1 arm A's `REFUSED` (question 1(c), whether today's text promises the refusal) and task 3 arm A's
`hardcoded` change. **The key's B and C answers of task 1 and B of task 3 are text keys** until the
compiler-engineer's prototype builds those arms.
