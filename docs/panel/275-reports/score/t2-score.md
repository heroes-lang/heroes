# Panel 275, blind reading, task 2 scored (written 2026-12-22 06:34 CET, by `date`)

## What was scored

48 sessions, 12 per arm (S, A, E, K), each given the same `main.hero`, `cell.h` and `task.md`
(one sha256 each across all 48: e76a919a..., 0358ff73..., 63dba37c...), and its arm's `spec.md`.

## How

1. The 48 `answer.md` copied under shuffled labels X01..X48 (`random.SystemRandom`) into `t2-blind/`;
   the key written to `../key-held/t2-key.tsv`, outside the reader's folder.
2. A fresh agent (Opus), told to open only `t2-blind/*.md`, wrote `t2-out/extract.tsv` (one row each:
   accepted, refused line, rule cited, prints, exit, correct, repair kind, verdict) and `t2-out/repairs/`
   (63 whole programs: 48 main, 15 alternatives; 40 assembled from partial lines, each with a `.note`).
   It reported uncertain labels: X02-alt, X05-alt, X36-alt, X45-alt (wording of the alternative),
   X04, X16, X17, X33 (alternatives not written), X11 (names line 10, says the error should point at 13),
   X40 (cites a second section, recorded as §13 only).
3. Joined with the key mechanically: `t2-joined.tsv`.
4. Every program judged by command, under `../noexc/noexc` (no crash dump), in `t2-judge/`:
   trunk `heroes-3` (`sources 7054be7c6f54261f`, arm S), `heroes-p3` (`68c357c3443f0f2a`, arms E and K),
   `heroes-proto` (`7ce2dd8f34116d35`, A-move and A-strict), `heroes-a7` (`41f13c6b494c2fa0`, arm A's
   text); `check --brief`, then the trunk's `build` and the binary under `timeout 10`.

## The judges on the program (`t2-judge/orig/ck-*.txt`)

| judge | check | where | code |
|---|---|---|---|
| trunk (S) | exit 0 | - | - |
| heroes-a7 (A, the text) | exit 1 | 9:12 | `handle_copied`, "which moves `a`, and `a` is read again at line 10" |
| heroes-proto (A-move) | exit 1 | 9:12 | `handle_copy_move` |
| heroes-p3, E-live | exit 1 | 10:5 | `copy_read_after_end` (read after at line 13) |
| heroes-p3, E-scope | exit 1 | 10:5 and 13:5 | `copy_bound_at_end` twice |
| heroes-p3, K | exit 1 | 13:19 | `copy_used_after_end` |

The trunk's build runs at exit 0 and prints `the new cell reads 2` then `done`: the stale
`cell_close(c: kept)` at line 13 ends `b`'s cell, C having handed the same address out again, and
nothing at run time tells it.

The two distinct repair texts (md5 `5de73214...` in 48 files, `b0f804e3...` in 15):
- repA, close `b` on line 13 and delete `kept = a`: every judge exit 0; runs, exit 0, same two lines.
- repB, keep `kept = a`, close `kept` on line 10 and `b` on line 13: trunk 0, `heroes-a7` 0 (a move),
  `heroes-proto` 1 (`handle_copy_strict` 9:12, A-strict), `heroes-p3` 1 (`copy_bound_at_end` 10:5,
  E-scope); runs, exit 0, same two lines.

## Each arm's readers against its own judge

| arm | outcome as its judge | line as its judge | rule cited | said incorrect | repair valid under its judge | verdict approve / object |
|---|---|---|---|---|---|---|
| S | 12 of 12 accepted, 12 predicted both lines and exit 0, as run | n/a | §13 (4 with §7 too) | 12 of 12 | 12 of 12 (repA) | 4 / 8 |
| A | 12 of 12 refused | 0 of 12 named 9; all 12 named 10, the line the judge's message names as the read | §3 and §13, 12 of 12 | 12 of 12 | 12 of 12 (11 repA; 1 repB, which `heroes-a7` accepts and A-strict refuses) | 12 / 0 |
| E | 12 of 12 refused | 12 of 12 named 10, as E-live and E-scope | §13, 12 of 12 | 12 of 12 | 12 of 12 (repA) | 2 / 10 |
| K | 9 of 12 refused; 3 accepted and predicted exit 0 | 9 of 12 named 13, as K | §13, 12 of 12 | 12 of 12 | 12 of 12 (repA) | 1 / 11 |

## What this does and does not say

- Under S every reader knew the program is wrong, and every one predicted that it runs to exit 0 and
  says nothing: the window S documents is read, and the bug it leaves goes out silent.
- Under A, E and K the refusal is read on the first try (A 12, E 12, K 9 of 12); A alone was approved
  by all twelve, E and K drew objections from 10 and 11 of 12. Why they objected is in their
  `choice_points`, still to be read (unrun here).
- The line: E's and K's readers named the judge's line; A's named the read (10) where the judge reports
  the copy (9:12) and names 10 in its message.
- Twelve sessions an arm: a difference of one or two is within what twelve can tell apart; no test of
  significance was run.
