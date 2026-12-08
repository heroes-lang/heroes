# 063: the gate ledger, one row per round's gate, what it cost the author's clock

**A dated record, append-only** (`.claude/rules/records.md` § A record is
never rewritten): one row per round of lanes gated, appended by the round's
closing commit, by the author's instruction of 2026-12-08, meant as: *put a
rule to write the durations of these full nets in a record, so we have
statistics* (`.claude/rules/verification.md` § The batch, *Every round's gate
writes its durations down*). A row is never rewritten; a reading since
falsified is answered by a later row.

**What a row is, and what it is not.** Each step of the gate runs under
`/usr/bin/time -p`, its suites side by side beside other work, so a row is
what a round cost the author's clock that day, a statistic to plan by. **It is
never the compiler's speed**: no claim that the compiler got faster or slower
rests on this table, which is `docs/measurements/061-the-latency-ledger.md`'s,
read on a still machine by the instrument `tests/harness/latency.hero`.

**The columns.** `round` the round's name; `head` the commit the gate judged
(`git rev-parse --short=9`); `defects` how many the round repaired; then, for
each step, `real` in seconds as `/usr/bin/time -p` printed it, with `user`
and `sys` where they say more than `real` does; `side by side` how many
processes ran at once in the step; `load` the one-minute load average read as
the step started and as it ended. A step that ran twice says why on its own
line beneath the row.

| round | judged | defects | seed, two stages, fixpoint | compiler's tests | net's own tests | full net, 4 side by side | its longest, `run` | `cache` alone | site's build | Rebel's index | answers rebuilt | answers re-read, 4 side by side | load |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 268 | `64d3db25a`, answered to `ec670412f` | 48 | 631.7 s (seed 12.9, stage 2 173.7, stage 3 167.8, emissions 84.0 and 193.3) | 476.9 s, user 350.0 | 831.2 s, user 600.3 | 8,719 s wall | 8,718.5 s, user 5,184.9 | 112.5 s | 427.2 s, user 935.5 | 835.3 s | 563.0 s and 493.7 s | 1,004 s wall | 2.4 to 7.4 |

Round 268, 2026-12-08: the first launch of the full net ran no suite, `xargs -I` refusing a line longer than its 255 bytes, and `cache` started beside the site's build and Rebel's index check; it was stopped after 26.2 s and run alone at the end, so the `cache` above is that second run. The answers were rebuilt twice, once over `00da09a35` and once over `ec670412f`, each with its fixpoint (`s2 = s3` both times). The re-read ran 25 jobs: the compiler's tests, the net's own tests, `unsupported`, `check`, `full`, `annotations`, `layout`, `records`, `spec`, `unseen` and Rebel's index whole, and `run`, `lines`, `determinism`, `warnings` and `emission` narrowed to the cases the answers moved.
