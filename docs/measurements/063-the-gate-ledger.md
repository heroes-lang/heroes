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
| 269 | `04600f2bb` and `a92bb23a6`, answered to `3c798e80b` | 5, and the author's 1b | 967.5 s (seed 12.2, stage 2 185.6, stage 3 285.0, emissions 182.4 and 302.3) | 619.2 s, user 473.5 | 1,016.2 s, user 752.3 | 15,084 s wall | 15,084.0 s, user 8,588.9 | 203.0 s | 615.8 s, user 1,086.8 | 1,128.7 s | none | 6,063 s wall | 2.6 to 52.9 |
| 270 | `675fe1b8e` and `30a544a11`, answered to `51a954259` | 7 | 625.5 s (seed 13.2, stage 2 167.5, stage 3 172.9, emissions 85.5 and 186.5) | 503.0 s, user 377.0 | 864.8 s, user 626.5 | 6,635 s wall | in four shards, the longest 2,979.3 s, user 1,856.4 | 90.8 s | 631.3 s, user 1,033.8 | 1,105.3 s | 494.1 s, and the compiler's tests again 452.4 s | 1,992 s wall | 1.6 to 11.7 |
| 271 | `0a46eaa80`, lane e-colour merged at `ea81a05d0` | 1, and the colouring | 617.0 s (seed 12.4, stage 2 166.3, stage 3 169.4, emissions 82.9 and 186.0) | 496.2 s, user 369.9 | 863.5 s, user 612.9 | 18,342 s wall, most of 19:33 to 22:17 the Mac asleep | in four shards, the longest 3,502.3 s, user 1,965.0 | 98.1 s | 571.1 s, user 1,016.3 | 1,023.5 s | none | 1,809 s wall | 2.2 to 13.6 |

Round 268, 2026-12-08: the first launch of the full net ran no suite, `xargs -I` refusing a line longer than its 255 bytes, and `cache` started beside the site's build and Rebel's index check; it was stopped after 26.2 s and run alone at the end, so the `cache` above is that second run. The answers were rebuilt twice, once over `00da09a35` and once over `ec670412f`, each with its fixpoint (`s2 = s3` both times). The re-read ran 25 jobs: the compiler's tests, the net's own tests, `unsupported`, `check`, `full`, `annotations`, `layout`, `records`, `spec`, `unseen` and Rebel's index whole, and `run`, `lines`, `determinism`, `warnings` and `emission` narrowed to the cases the answers moved.

Round 269, 2026-12-09: part A judged `04600f2bb`, before lane b-enc's last commit (defect 3207, one file of Rebel's library) was merged, and the net's own tests ran again over `a92bb23a6` beside the full net (1,269.1 s, 799). Beside part A the whole `emission` was blessed on this Mac (1,757.6 s), the answer the author's 1b owed, and the Linux arm64 container read, blessed and read `emission` again (02:25 to 04:23); lane b-enc's load generator ran during stage 3 (load 52.9). The answers moved no compiler source, so nothing was rebuilt; they were re-read beside `run` and `warnings`, ten jobs four at a time, which is part of why `run` took 15,084 s against round 268's 8,718.5. Two reds of that re-read ran again beside `run` alone and read green: the net's own tests (the thesis instrument's run had ended at a non-zero exit naming no test; 2,064.9 s, 799) and `probe` (`fixedbugs-259` stopped at the 600 s watchdog; 3,788.9 s, 31); `cache` ran beside that `probe` and read 9 green, so it was not run again alone.

Round 270, 2026-12-09: `run` ran in four shards (`run 1/4` to `4/4`), by the author's answer *1a* of that day, and the full net read 6,635 s of wall against round 268's 8,719 and round 269's 15,084, its longest suite now `determinism`, 3,248.9 s; one round, so a reading and not yet a rate. Part A judged `675fe1b8e`, every lane but c-ci merged, and blessed the eight new `run` cases' emissions narrowed to defects 3211, 3212, 3215 and 3214 (67.1, 18.0, 17.7 and 19.3 s). Its compiler's own tests read one red, defect 2355's test finding defect 3212's `library_defined` handing clang `-g`, answered in `30a544a11` with lane c-ci's merge, the compiler rebuilt (fixpoint `s2 = s3`) and its tests read 2,566 green. Part B judged `30a544a11`: `run 1/4` and `2/4` exited 2 at 103.5 s, four builds of the harness at once over a cold cache racing on the replaced probe's object, filed as defect 3216 and read green alone (1,971.8 and 1,953.2 s, 351 and 352); `runtime` read defect 3214's pool unnamed, answered in `51a954259` and read 15 green alone. The re-read ran `runtime` alone, then `run 1/4`, `run 2/4`, the net's own tests, `canonical`, `spec` and `probe`, four at a time.

Round 271, 2026-12-09: defect 3216 alone, the author's *1a*, and the four `run` shards started together over a compiler just rebuilt, so every probe cache cold: none exited 2 (351, 352, 351, 352), where two had at round 270's gate. The full net's 18,342 s are no cost to plan by: the Mac slept with its lid closed for most of 19:33 to 22:17 (`pmset -g log`, read at 22:17; `emission` and `lines` read 11,421.6 and 11,051.5 s of wall against 948.7 and 882.7 of user), and a session beside it read the load at 120 at 22:19 and this one 73 at 22:21, as the machine woke; `caffeinate -i -s` held it from 22:17. The four shards took the pool's four places at once and every other suite waited for them, about 58 minutes; a next gate puts two shards and the longest suites first, interleaved. Lane e-colour, the author's request of that evening (the colouring of the site and of VS Code), merged after the gate at `ea81a05d0`, and the suites it touches read once: `spec`, `records`, `unseen`, `canonical`, `probe`, the net's own tests (800) and the site's build, all green.
