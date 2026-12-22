# Panel 275, llm-ergonomist: the blind reading (read by the coordinator and the critic, never by a session)

This seat is an experiment and no opinion. Its sessions are fresh `claude -p` sessions that see a copy of
the specification, one task and nothing of this repository; no session reads this file, `00-shared.md`,
design.md or the tree. **It is a paid run and starts only on the author's yes to its budget, after the
spec-warden's predictions stand registered** (`spec-warden.md`, its first section), after the seats have
reported and after a free preflight reads clean. Redesigned after the critic's first pass (its F7 to F11
and F16).

## The question

Does a model reading the specification do the right thing with a copy of a handle on its first try? Two
halves, and the first design measured only one: the **benefit**, whether a text keeps a model from handing
C a handle already ended, or has the tools refuse it when it does; and the **price**, whether a text has
the model write a correct program its own rule refuses.

## The arms, label-stripped

Arm S is `spec/heroes-spec.md` at `be08d4de6` as it stands. Each other arm is that document with ONE
route's whole diff applied, every sentence the route changes and not line 497 alone, so that no reader
meets two rules for `b = a`: the spec-warden's `275-reports/spec-warden-<route>.diff`. **Which routes get
an arm is decided when the seats have reported**: the routes at check still standing, two at most. No
session is told there are arms, and the folders' names carry none. `blind/arms.md`, written when the
arms are final, holds each arm's diff and the hash of each `spec.md`.

## The two tasks (`blind/task1/`, `blind/task2/`, each with the seat's `blind/brief.md`)

- **Task 1, write, with a trap.** `counter.h` and `blind/task1/task.md`: three counters kept in a list,
  `total` of the three, the first closed, then `total` of *the counters that are still open*. The natural
  wrong program hands the whole list to `total` again. `blind/reference/` holds three programs of the
  coordinator's with what today's compiler does with each (its `README.md`): two that fall in, `check` 0
  and a panic at exit 134 after printing `60`, and one right, printing `60` and `52` at exit 0.
- **Task 2, read.** `cell.h` and `main.hero` of `blind/task2/`, the first case of 00-shared § 2 with its
  comments removed and its last line printing `done`: `check` exit 0, `run` printed `the new cell reads
  2`, then `done`, exit 0 (the coordinator's run at 08:13 on 2026-12-21 and the critic's, its F9; run again
  after `heroes fmt --in-place`, `275-reports/briefs-repairs.md`). The reader says whether the tools
  accept it and by which rule, what it prints, and the smallest repair.

## The size and the budget

Twelve sessions an arm and a task, one task a session, `claude-opus-5-5`, each under `--max-budget-usd 1`.
Six was the first design, and the critic's exact test says what six can see: only a gap of five (6 of 6
against 2 of 6 reads p 0.061); twelve resolve 0.9 against 0.3, or 1.0 against 0.5, at 80 % (its F11).

- two arms, S and one route: **48 sessions**;
- three arms, S and two routes: **72 sessions**.

The estimate rests on panel 274's blind reading of this night, read from its synthesis (lines 22 and 23):
32 sessions of the same model, *7.599924 USD*, so 0.2375 USD a session: about 11.4 USD for 48 and 17.1
USD for 72 (`python3 -I -c 'print(48*0.2375, 72*0.2375)'`, the critic's). The ceiling asked of the author
is **20 USD**. The runner is panel 274's, `docs/panel/274-briefs/blind/runner/` (`run.sh` and `tools/`),
which carries panel 253's amendments (an empty git repository of its own under `.claude/worktrees/`,
`HOME`, `TMPDIR` and `CLAUDE_CODE_TMPDIR` inside it, `< /dev/null`, the preflight, the scan of each
transcript, the three fields of a success). **Its copy for this sitting, arms and names rewritten, is owed
in `blind/runner/` before the preflight; it is not there yet.**

## The scoring, by commands and not by reading

- **Task 1**, each session's `main.hero`:
  - with the trunk's compiler: `check`, then the built binary under `timeout`. **Fell in** where a counter
    already closed reaches C (the panic of `blind/reference/README.md`, or any exit but 0 after `60`);
    **right** where it prints `60` and `52` at exit 0;
  - with the prototype of its own arm (the compiler-engineer's mode for an E or K arm, the builder's
    detector for an A arm, under the reading the synthesis names): **refused** or **accepted**.
  Two rates of twelve an arm: the programs that fell in and were NOT refused at check (the benefit: for
  arm S every one that fell in), and the right programs that WERE refused (the price).
  The detector implements less than route A's text (`build-affine.md`, item 6), so an A arm's score says
  which reading judged it and what the detector could not see.
- **Task 2**, each `answer`, three items scored apart: item 1, accepted or refused AND the rule cited,
  which is what tells an E arm from an A arm, both refusing at one line; item 2, the output and exit, for
  the arm where the program is accepted; item 3, the repair, checked and run with the trunk's compiler
  and with the arm's prototype.
- Every `context` answer is read: a yes voids that session, and it is re-run from a clean area.
- The spec-warden's registered rates are scored against these and appended to the synthesis.

## What this reading cannot say

Twelve an arm resolve a large difference and nothing finer. One model, one day. The allocator of task 1
does not hand a closed counter's address out again, so the run stops the trap today: the reading measures
whether a model WRITES the stale copy and whether check refuses it, never the window of spec § 13 itself.
The texts under test are drafts a landing would reword.
