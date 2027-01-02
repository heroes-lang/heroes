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
| 272 | `2431b724e`, lanes c-ci2 and e-colour2 merged | 0, the author's 1a to 5a | 608.3 s (seed 12.0, stage 2 164.8, stage 3 165.6, emissions 82.5 and 183.4) | none, `compiler/` unmoved | 1,000.9 s, user 736.7 | none: six suites, 4 side by side, 1,755 s wall | none; the longest suite, `probe`, 1,754.7 s, user 1,567.9 | none | 371.7 s, user 904.0, under the deploy's npm; 341.0 s, user 840.4, under this Mac's | none | none | none | 1.7 to 5.2 |
| 274 | `988875b35`, every lane of the first push merged | 27 defects, 17 tasks and 4 features named in its 52 commits' bodies | 1,088.7 s (seed 13.0, stage 2 129.9, stage 3 348.3, emissions 190.1 and 407.4) | none, left to the CI by the author's word | none, left to the CI | stopped by the author's word: `run 1/4`, `3/4` and `4/4` read to their end, 4 side by side | in four shards, the longest 4,550.0 s, user 2,258.9 | none | none, the deploy's own build after the push | none, Rebel's pipeline after the push | none | the three Linux-blessed emissions read on this Mac, not timed | 15.2 to 10.3 |
| 274, second push | `3a5073d8f` for the compiler, `b367bbec6` for the rest, `compiler/`, `runtime/` and `seed/` byte-equal between them; the Linux bless merged at `39496c287` | 38 defects, 7 tasks and 2 features named in its commits and merges, defect 3287 the bless's | 737.0 s (seed 17.6, stage 2 96.7, stage 3 264.1, emissions 106.5 and 252.1) | 697.0 s, user 526.4 | 1,196.5 s, user 846.5 | none, the CI's by the author's word of 2026-12-11: five of its suites, 2 side by side | none; the longest suite read, `lines`, 1,794.6 s, user 1,174.4 | none | 369.5 s, user 930.4 | 707.3 s, and lab and invoice built and run by `rebel_apps` in 352.4 s | none | none | 2.4 to 6.3 |
| 274, third push | `4477d2d71`, its three blocks over one tree and one compiler; defect 3297's index merged at `fb8cfa45f`, its tree byte-equal to the lane's `7e50145b0`, which read the index check; the author's answers at `dba790b2a` | 17 defects, 6 tasks and 2 features named in its commits and merges, defect 3297 the gate's | 647.2 s (seed 12.4, stage 2 173.9, stage 3 173.3, emissions 87.0 and 200.6) | 632.8 s, user 484.1 | 2,028.3 s, user 1,300.9 | none, the CI's by the author's word of 2026-12-11: `records`, `unseen`, `lines`, `rebel` and `canonical` read, and three repairs' `run` cases, 2 blocks side by side | none; the longest suite read, `lines`, 1,648.8 s, user 1,073.8 | none | 362.1 s, user 879.8, and over `dba790b2a` 421.1 s, user 1,039.9, 680 pages each | 1,618.6 s, red, defect 3297; in its lane written again in 664.8 s and read green in 539.7 s | none | none | 2.4 to 12.3 at its steps; 42.8 by `uptime` at 01:02:06, the Linux bless beside it, stopped then |
| 274, fourth push | `a720e42a5` by the files' times, its head unrecorded (the seed's log written at 05:16:01, two minutes after that merge, the newest commit then); then defects 3308 (`20455a3e0`, fast-forwarded) and 3309 (`1b861804b`) by their own cases | 6 defects, 3304 to 3309, and the latency close (`e7fc8e972`) | 632.2 s (seed 12.8, stage 2 176.4, stage 3 170.0, emissions 84.6 and 188.4) | 510.4 s, user 385.3 | 1,034.3 s, user 732.7 | none: `emission` 1,613.6 s and `lines` 1,515.9 s whole, `rebel` 553.9 s, `canonical` 211.9 s, `records` 105.2 s, `runtime` 53.4 s, `unseen` 16.8 s | none whole; the families `handler` 1,096.2 s, `callback` 712.3 s, defect 2919's 281.2 s, `signal` 230.1 s, `watchdog` 227.3 s | none | 314.2 s, user 754.5 | 611.4 s, user 569.6 | none | none | unread |
| 274, fifth push, the close | `2a7332c2b` with the close's texts and task 3171's leg moved back into `ci.yml` | 3 defects (3311, 3312, 3314), and tasks 3004, 3015 and 3171 closed on their runs | 943.6 s (stage 2 227.4, built by the seed's compiler of an earlier step; stage 3 188.1; the fixpoint 528.2, stage 4 and the two emissions) | 774.1 s, user 545.2 | 1,070.5 s, user 706.0 | none: 4 side by side, `records` 242.9 s, `unseen` 27.6 s, `spec` 33.8 s, `latency` 25.7 s, `layout` 24.3 s, `runtime` 75.3 s, the hooks' tests 92.0 s, and after the leg's move `records` 131.1 s, `unseen` 22.6 s, `spec` 29.3 s, `canonical` 320.2 s | none whole; defect 3312's two cases 46.8 s, 3311's 38.7 s, the witness 37.5 s, the burnt fibre 28.4 s | 216.3 s, user 46.3 | 379.3 s, user 940.1 | none, `rebel/` unmoved | none | none | 2.65 to 9.23, the one-minute load at each item's start and end |
| r-3321 | `d0fe14259`, lane r-3321 merged with `origin/main` at `1b92cd38e`; answered to `8c6a47908` | 3 (3321, 3322, 3323) | 506.5 s (seed 11.8, stage 2 68.3, stage 3 69.4, stage 4 179.8, emissions 88.9 and 88.4) | 532.5 s, user 405.7 | 1,042.9 s, user 708.6 | 10,623 s wall, user 18,906.0, across this Mac's hibernation from 23:55:41 to 00:02:45 and a load up to 228.85: the night's cost, not the gate's | 10,623.4 s, user 5,763.7, one case red at a timeout and green alone in 93.7 s; in the second pass 9,255.5 s, user 5,516.9 | 91.1 s, user 43.9; in the second pass 115.9 s, user 44.3 | 283.2 s, user 660.6, 680 pages, over `8c6a47908` | none, `rebel/` unmoved | 731.8 s (seed 11.9, stage 2 178.1, stage 3 180.8, stage 4 183.0, emissions 89.5 and 88.6) | 9,256 s wall, user 10,265.7: `run` 9,255.5 s, `emission` 2,455.1, `probe` 2,125.3, the net's own tests 1,352.2, `canonical` 306.2, `records` 125.2, `runtime` 81.7, `spec` 30.2, `unseen` 22.9 | 1.20 to 18.66 at the first pass's steps, 228.85 between them at 00:04:01; 2.25 to 8.07 at the second's |
| r-dt | gates A and B: `ac3ef1f01`, whose `compiler/`, `runtime/` and `seed/` are `963e1668c`'s, the blessings' commit adding 31 files of `tests/emission/` alone; gate C: `fa993e627`, stopped at its first two reds, then `027b24df0`, the head pushed | 27 defects, 7 tasks, 8 features and decision 3337 named in the subjects of the 95 commits and 54 merges over `11fd65519`; the gate's: `layout/concat` (`7c5367c4d`, defect 3388 as the coordinator filed it), the hints fixture of `surface` (`055e55aa6`), the `fetch` floor 108 to 145 (`e48469861`) | 808.6 s (seed 12.3, stage 2 92.6, stage 3 322.9, stage 4 46.8, emissions 270.6 and 63.4), over `963e1668c` | 911.1 s, user 616.6, 2,852 tests | 1,413.5 s, user 773.8, 867 tests | 7,060.2 s wall, user 12,113.2, 5 side by side over `ac3ef1f01`: 33 jobs, 18,092 passed, 0 failed, 50 skipped; nine withheld for gate C | four shards, 2,931.2 to 3,118.9 s, user 1,214.2 to 1,457.3; the longest suite `determinism`, 4,128.7 s, user 1,576.7 | 117.8 s, user 28.0, sys 35.8, over `027b24df0`, on 2026-12-23 | 142.5 s, user 257.4, 680 pages, over `027b24df0`, on the charger | 283.2 s, user 217.4, over `027b24df0`, `rebel/` having moved | 1,311.1 s over `027b24df0` (seed 18.4, stage 2 179.9, stage 3 456.0, stage 4 58.6, emissions 509.7 and 88.5) | 3,385 s and 2,345 s of wall, 20:13:02 to 21:09:27 and 22:16:53 to 22:55:58, 4 side by side with the lanes' two builds counted out: the compiler's own tests 1,114.5 s, user 657.4, 2,874 tests; the net's own tests 1,455.9 s, user 791.2, 869 tests; `surface` 571.2, `canonical` 201.7, `records` 188.3, `layout` 175.5, `fetch` 94.8, `spec` 22.4, `unseen` 17.5; `run` 1/4 2,588.5, 2/4 2,442.7 and 3/4 2,269.3, `probe` 726.2, `annotations` 74.9, `control` 73.2, `special` 67.9, `compat` 65.7, `runtime` 54.8, `fixes` 35.0, `lldb` 27.8, `check` 16.7 and ten more under 15 s each; after the battery's stop, from 22:16:53 on the charger, `corpus` 457.3, `rebel` 186.1 and the hooks' tests 140.5; `run` 4/4 2,344.7; `latency` 9.7 on 2026-12-23 | 3.31 at gate B's start, 62.33 at 16:18:40 and 115.18 at its end, 17:10:56, other lanes building beside it; 6.94 to 65.18 in gate C over `027b24df0` |
| r-dt-next | the whole gate over `7ea212bcd`; its reds and what their repairs reach over `02bec4917`, the head pushed but for this row | 21 defects, 6 features and task 3158 named in the subjects of the 107 commits and 47 merges over `c8d15a51d`; the gate's: the macOS floor's note on every `run` (`03b9917d9`), seventeen emissions unblessed (`8cbe78f05`), four of the compiler's and the net's own tests (`aff4c8c33`, `6843a7a56`, `95ee3a049`, `6c34b1974`), `order` (`c4d149af8`), the `full` floor 71 to 89 (`b83242ad9`), the net's link tests in a module of their own (`0d5da2fbd`) | 1,184.0 s (stage 2 90.4, stage 3 435.1, stage 4 159.3, emissions 221.3 and 277.8), the seed's own chain beside them, 1,365.9 s (31.1, 210.2 and 1,124.6), which writes the same C | 1,836.1 s, user 839.9, 2,972 tests, 3 failed | 3,020.0 s, user 1,214.7, 899 tests, 1 failed and 2 skipped | 8,239 s of wall, 10:43:06 to 13:00:25, user 19,784.2, 6 side by side over `7ea212bcd`: 64 jobs, 47 green and 17 red; the suites 20,264 passed, 47 failed | eight shards, 1,799.2 to 2,347.3 s, user 729.4 to 1,007.7; the longest suite the net's own tests | 185.2 s, user 34.3, sys 53.6 | 301.6 s, user 411.0 | 578.5 s, user 404.4 | over `02bec4917`'s sources 855.0 s (stage 2 302.5, stage 3 310.5, stage 4 56.3, emissions 103.4 and 82.4), the seed's chain beside them, 689.1 s (21.2, 174.7 and 493.2), which writes the same C | 2,841 s of wall, 15:10:51 to 15:58:12, user 4,897.4, 6 side by side over `02bec4917`: 24 jobs, 23 green, the one red a job that called its cases by a word the net does not take; the suites 10,912 passed, 0 failed; those twenty cases by their names, 3 side by side, 20 passed | 9.96 at the pool's start, 70.12 the highest read, 11:15, and 6.98 at its end; the second pass 5.27, 28.76 and 4.92 |
| r-dt-close | the whole gate over `145d4c30a`; its reds and what their repairs reach over `943a456bf`, the head pushed but for this row | 22 defects, 20 of them the round's own and 3401 and 3408 closed already, task 3350 and decision 3337 named in the subjects of the 40 commits and 18 merges over `37f4f5afd`, the seed's refresh among them; the gate's: the net's spellings read where the note's row stands (`dc46f856a`), the variables a case admits (`104683b5a`), three `# ORDER:` marks and one citation (`943a456bf`) | 1,057.6 s (stage 2 87.8, stage 3 418.0, stage 4 116.0, emissions 156.1 and 279.7), the refreshed seed's own chain beside them, 1,889.8 s (33.8, 461.1 and 1,394.9), which writes the same C | 2,462.4 s, user 733.3, 2,999 tests, all passed | 3,508.4 s, user 1,155.9, 908 tests, 3 failed and 2 skipped | 8,318 s of wall, 17:53:49 to 20:12:27, user 17,277.8, 6 side by side over `145d4c30a`: 64 jobs, 61 green and 3 red; the suites 20,365 passed, 2 failed | eight shards, 2,193.6 to 3,417.6 s, user 695.7 to 1,137.6; the longest suite the net's own tests | 200.5 s, user 29.1, sys 50.2 | 177.7 s, user 290.9 | 387.1 s, user 294.4 | over `943a456bf`'s sources 2,228.4 s (stage 2 430.4, stage 3 510.9, stage 4 170.7, emissions 620.8 and 495.6), the seed's chain beside them, 1,348.0 s (23.8, 408.2 and 916.1), which writes the same C | 3,386 s of wall, 21:32:41 to 22:29:07, user 3,450.1, 6 side by side over `943a456bf`: 12 jobs, all green, the compiler's 2,999 tests, the net's own 908, 2 of them skipped, and nine suites, 1,887 passed, 0 failed; `cache` alone after them, 96.5 s, user 40.4, sys 24.7 | 12.32 at the pool's start, 72.49 the highest read, 18:33, and 3.00 at its end; the second pass 23.77, 38.54 and 21.87 |
| r-dt-third | the whole gate over `4dc0bec7c`; its reds and what their repairs reach over `110a6e8be`, and on the names the push gives its cases, first over made-up ones and then over the ones it carries | 45 names of defects, seven of them letters their defects bore before a number, and feature 3349 in the subjects of the 122 commits and 60 merges from `4d602494d` to `110a6e8be`; the gate's: `d5e4e5b61`, `b400fdec2`, `b617a0a44`, `bf9c46c01`, `08c02e90e`, `6210dcee6` and `110a6e8be`; the names': `f7ea6e766` and `c566c873d`, and `4d3155572` and `f4e2dd61e`, which they told | 1,436.7 s (stage 2 490.04, stage 3 434.94, stage 4 82.25, emissions 196.78 and 232.72), the refreshed seed's own chain beside them, 1,017.6 s (39.22, 709.39 and 269.01), which writes the same C | 1,317.0 s, user 748.2, 3,128 tests, all passed | 2,549.9 s, user 1,167.9, 926 tests, 0 failed and 2 skipped | 6,313 s of wall, 17:45:47 to 19:31:00, user 16,728.8, 6 side by side over `4dc0bec7c`: 64 jobs, 56 green and 8 red; the suites 20,872 passed, 23 failed | 8 shards, 1,623.9 to 2,335.8 s, user 671.9 to 1,091.8; the longest job ntests | 154.5 s, user 28.8, sys 44.2 | 0.3 s, user 0.1 | 329.9 s, user 262.4 | the rehearsal's compiler 325 s by the clock, `check-harness` beside it; the names' own two, 330.1 s and 259.1 s | over the made-up names, 21:18:06 to 21:54:12, 4 side by side, 17 jobs: the compiler's own tests, 3,128, all passed; the net's own, 927, 1 failed and 2 skipped (`order`'s, `4d3155572`); the package index's, 2,749, all passed; `annotations` 1,774; `emission` whole, 4,967 passed and the 19 the names moved; 90 readings of the renamed cases, all green; and on the names the push carries, the 32 defects' cases by name, 130 readings, all green, with `annotations` 1,774, `records` 39, `spec` 42 and `order` 3 | 8.58 as it began, 20.38 the highest, 1.97 at its end; `check compiler/main.hero` on a still machine, best of 5 after one discarded, 4.60 and 4.61 s by the compiler of `4d602494d`, 4.65 by the round's |
| r-dt-four | the whole gate over `24d4a8bd1`; its reds and what their repairs reach over `19aba412a` | 16 defects, 3329, 3330, 3339, 3452, 3468, 3469, 3471, 3472, 3473, 3493, 3494, 3503, 3504, 3506, 3507 and 3517, and the ratification of panels 277 and 278, in the 33 commits and 13 merges over `c6f9341b0`; the gate's: `1a018282f` and `19aba412a` | 2,313.3 s (stage 2 758.12, stage 3 493.23, stage 4 168.63, emissions 612.18 and 281.12), the seed not refreshed and its own chain beside them, 1,588.1 s (143.07, 914.95 and 530.06), which writes the same C | 1,246.8 s, user 729.6, 3,146 tests, 1 failed; over the repairs 1,188.7 s, all passed | 3,026.6 s, user 1,174.8, 931 tests, 0 failed and 3 skipped | 6,706 s of wall, 13:54:45 to 15:46:31, user 16,915.6, 6 side by side: 64 jobs, 60 green and 4 red; the suites 21,069 passed, 2 failed | 8 shards, 1,599.9 to 2,876.4 s, user 693.5 to 1,146.9; the longest job ntests | 126.8 s, user 28.5, sys 36.8 | 0.3 s, no packages there; over the repairs 234.0 s, user 302.1 | 338.2 s, user 266.3 | the repairs' compiler 479.9 s by the clock, beside the gate | over the repairs, 16:23:33 to 16:45:55: 14 jobs, all green, the fixpoint by two stages, the two programs' own check, and the eleven readings of the suites the repairs touch, 7,420 passed, 0 failed | 19.82 as it began, 114.29 the highest, 4.56 at its end: not a still machine |
| r-dt-five | the whole gate over `2f204dc87`; its reds and what their repairs reach over `c0227a51b` | 34 defects, 3419, 3453, 3474, 3491, 3492, 3495, 3496, 3502, 3505, 3508, 3509, 3510, 3512, 3513, 3514, 3515, 3516, 3518, 3519, 3521, 3523, 3524, 3525, 3527, 3528, 3529, 3530, 3532, 3534, 3536, 3537, 3538, 3542 and 3543, and 3520 but its second link on macOS, in the 86 commits and 44 merges over `e4778a2c2`; the gate's: `b06828bff`, `ba2edc899`, `024087759`, `2305868fb`, `59ca303bc`, `01eec2bd6` and `c0227a51b` | 1,496.1 s (stage 2 524.63, stage 3 53.09, its cache warm from a build made before the gate, stage 4 144.73, emissions 391.01 and 382.61), the seed not refreshed and its own chain beside them, 1,309.4 s (54.15, 846.35 and 408.88), which writes the same C | 1,546.8 s, user 832.9, 3,187 tests, 2 failed; over the repairs 1,535.7 s, user 776.2, 3,187 tests, 0 failed | 3,421.2 s, user 1,328.7, 946 tests, 0 failed and 3 skipped; over the repairs 2,535.1 s, user 1,120.5, 946 tests, 0 failed and 3 skipped | 9,813 s of wall, 20:43:07 to 23:26:40, user 19,245.9, 6 side by side: 64 jobs, 51 green, 12 red and `cache` cut; the suites 21,753 passed, 9 failed | 8 shards, 1,987.5 to 3,069.9 s, user 748.2 to 1,186.6; the longest job ntests | cut as it ran, by the editor's restart; over the repairs 131.5 s, user 30.4, green | red for want of the tree's own compiler; over the repairs 169.1 s, green | 757.8 s, user 326.3 | the repairs' compiler 774.1 s by the clock, beside the gate | 6,240 s of wall, 23:36:55 to 01:20:55, user 11,359.1, 6 side by side: 35 jobs, 34 green and 1 red by the clock alone, green run alone; the suites 11,380 passed | 9.49 as it began, 73.65 the highest, 20.03 at its last job: not a still machine |
| r-dt-six | the whole gate over `03248cbc3`; its one red over `544400ea8` | 9 defects, 3539, 3541, 3545, 3547, 3551, 3552, 3553, 3554 and 3520's last part, and a change of 3555's case that does not repair it, in the 21 commits and 6 merges over `aba2dae80`; the gate's: `544400ea8` | 872.1 s (stage 2 342.38, stage 3 57.27, stage 4 77.79, emissions 179.05 and 215.66), the seed not refreshed and its own chain beside them, 796.9 s (23.26, 519.02 and 254.63), which writes the same C | 874.3 s, user 507.2, 3,218 tests, all passed | 1,442.0 s, user 737.0, 947 tests, 2 failed and 3 skipped | 7,345 s of wall, 14:51:50 to 16:54:15, user 17,010.3, 6 side by side: 63 jobs, 62 green and 1 red, `ntests`; the suites 21,954 passed, 0 failed | 8 shards, 1,723.3 to 2,045.4 s, user 688.0 to 856.9; the longest job run-7of8 | 259.9 s, user 40.8, sys 65.5 | 246.4 s, user 311.1 | not read, no file of `rebel/` having moved | none, the compiler being the same | over `544400ea8`: the tests of the two files it changed, 14 and 41, of the two that use them, 39 and 165, all passed, and `spec` whole, 42 passed | 6.80 as it began, 50.72 the highest, 8.11 at its end: not a still machine |

Round 268, 2026-12-08: the first launch of the full net ran no suite, `xargs -I` refusing a line longer than its 255 bytes, and `cache` started beside the site's build and Rebel's index check; it was stopped after 26.2 s and run alone at the end, so the `cache` above is that second run. The answers were rebuilt twice, once over `00da09a35` and once over `ec670412f`, each with its fixpoint (`s2 = s3` both times). The re-read ran 25 jobs: the compiler's tests, the net's own tests, `unsupported`, `check`, `full`, `annotations`, `layout`, `records`, `spec`, `unseen` and Rebel's index whole, and `run`, `lines`, `determinism`, `warnings` and `emission` narrowed to the cases the answers moved.

Round 269, 2026-12-09: part A judged `04600f2bb`, before lane b-enc's last commit (defect 3207, one file of Rebel's library) was merged, and the net's own tests ran again over `a92bb23a6` beside the full net (1,269.1 s, 799). Beside part A the whole `emission` was blessed on this Mac (1,757.6 s), the answer the author's 1b owed, and the Linux arm64 container read, blessed and read `emission` again (02:25 to 04:23); lane b-enc's load generator ran during stage 3 (load 52.9). The answers moved no compiler source, so nothing was rebuilt; they were re-read beside `run` and `warnings`, ten jobs four at a time, which is part of why `run` took 15,084 s against round 268's 8,718.5. Two reds of that re-read ran again beside `run` alone and read green: the net's own tests (the thesis instrument's run had ended at a non-zero exit naming no test; 2,064.9 s, 799) and `probe` (`fixedbugs-259` stopped at the 600 s watchdog; 3,788.9 s, 31); `cache` ran beside that `probe` and read 9 green, so it was not run again alone.

Round 270, 2026-12-09: `run` ran in four shards (`run 1/4` to `4/4`), by the author's answer *1a* of that day, and the full net read 6,635 s of wall against round 268's 8,719 and round 269's 15,084, its longest suite now `determinism`, 3,248.9 s; one round, so a reading and not yet a rate. Part A judged `675fe1b8e`, every lane but c-ci merged, and blessed the eight new `run` cases' emissions narrowed to defects 3211, 3212, 3215 and 3214 (67.1, 18.0, 17.7 and 19.3 s). Its compiler's own tests read one red, defect 2355's test finding defect 3212's `library_defined` handing clang `-g`, answered in `30a544a11` with lane c-ci's merge, the compiler rebuilt (fixpoint `s2 = s3`) and its tests read 2,566 green. Part B judged `30a544a11`: `run 1/4` and `2/4` exited 2 at 103.5 s, four builds of the harness at once over a cold cache racing on the replaced probe's object, filed as defect 3216 and read green alone (1,971.8 and 1,953.2 s, 351 and 352); `runtime` read defect 3214's pool unnamed, answered in `51a954259` and read 15 green alone. The re-read ran `runtime` alone, then `run 1/4`, `run 2/4`, the net's own tests, `canonical`, `spec` and `probe`, four at a time.

Round 271, 2026-12-09: defect 3216 alone, the author's *1a*, and the four `run` shards started together over a compiler just rebuilt, so every probe cache cold: none exited 2 (351, 352, 351, 352), where two had at round 270's gate. The full net's 18,342 s are no cost to plan by: the Mac slept with its lid closed for most of 19:33 to 22:17 (`pmset -g log`, read at 22:17; `emission` and `lines` read 11,421.6 and 11,051.5 s of wall against 948.7 and 882.7 of user), and a session beside it read the load at 120 at 22:19 and this one 73 at 22:21, as the machine woke; `caffeinate -i -s` held it from 22:17. The four shards took the pool's four places at once and every other suite waited for them, about 58 minutes; a next gate puts two shards and the longest suites first, interleaved. Lane e-colour, the author's request of that evening (the colouring of the site and of VS Code), merged after the gate at `ea81a05d0`, and the suites it touches read once: `spec`, `records`, `unseen`, `canonical`, `probe`, the net's own tests (800) and the site's build, all green.

Round 272, 2026-12-10: no defect, the author's answers *1a* to *5a* of 2026-12-09 on the colouring of the site and of VS Code and on Darwin's parts, in two lanes, c-ci2 (`59bd0f96b`) and e-colour2 (`46d03623e` and `ef2d16fc9`). `compiler/`, `runtime/` and `seed/` stood byte-equal to `295ffb2a1`'s, so the gate was the map's rows for the paths the round moved (`.claude/rules/verification.md` § What gates what): the two-stage build only to give the gate a compiler of its own tree, its fixpoint `s2 = s3` and its sources `37d1bd6941195195`; then `spec` 42, `records` 37, `unseen` 3, `canonical` 2 and `probe` 31, every one 0 failed, and the net's own tests 801, four at a time; beside them the site's build twice, `site/package*.json` having moved, under the deploy's Node 22.23.5 and npm 10.9.9 and then under this Mac's Node 26.13.1 and npm 11.20.0, 680 pages each and 7,463,029 characters painted alike by VS Code's grammar under Heroes Night and by the site. No compiler tests, no full net, no `cache` and no Rebel index check: none is a row of the paths this round moved.

Round 274, 2026-12-11: the first push of M-homed-issues' close. The gate started at 19:55:43 and was killed at stage 2 by an account change, and started again at 20:00:24 over `988875b35`; stage 3 judged, `compiler/library_source.hero` having moved since the seed's refresh, its sources `02dee82c2212442b` the tree's, fixpoint `s2 = s3`. The four `run` shards read 356, 357 and 355 passed, 0 failed, from about 20:18 to 21:34; beside them five lanes' agents and one container, and the one-minute load read 109 at 21:15 (sanitized runs of the gate and of a lane's case loop together, 34% of the CPU in the kernel), after which every lane's heavy step took a machine-wide token, one at a time. At 21:45:43 the gate was stopped by the author's word, given in Italian before 21:45:20 by `date` and meant as: *why run the whole net now? send it to the CI*: `run 2/4`, `determinism`, `probe` and `emission` unfinished, and the compiler's own tests, the net's own tests, the rest of the net, `cache`, the site's build and Rebel's index check are the CI's legs after the push, not this Mac's. The Linux arm64 container read `emission` in four shards over the same tree (1,146, 1,143, 1,143 and 1,135 passed), three cases red as nothing blessed, blessed narrowed to them in 206.8 s and read green after; on this Mac the three read 6 and 3 passed with the Linux bytes, so this Mac skips none of them and the bytes are the same on both.

Round 274, its second push, 2026-12-12: the gate ran in two halves over one compiler, after this Mac restarted at 14:31 (`last` records a shutdown and a reboot at 14:31, the cause unread) and killed the gates then running. The compiler half judged `3a5073d8f` in a detached worktree from 15:21:02: stage 3's sources `70df33f620bf81e4`, the tree's, fixpoint `s2 = s3`, the compiler's own tests 2,626 passed. Its first try, over `0c6826962`, was stopped at 15:06:42 just after stage 3, defect 3286's repair having moved `compiler/measure/pinned.hero` and the key with it. The net half judged `b367bbec6`, whose `compiler/`, `runtime/` and `seed/` stood byte-equal to `3a5073d8f`'s (`git diff --stat` empty), with that stage 3 copied in and its key read equal to the tree's, in two blocks side by side from 15:53:49: in one the seed checks of the harness's two roots, the net's own tests (839), `records` 37, `unseen` 3 and `lines` 1,449 with 9 skipped, each a package `pkg-config` does not know here; in the other Rebel's index check, lab and invoice built and run by `rebel_apps` (2 passed, coverage whole: 187 faces listed by 31 applications), `rebel` 22, `canonical` 2 and the site's build, 680 pages; every one 0 failed. Beside them lane r-3264's gate over defect 3278's first part held a heavy token throughout, and from 16:32:09 the Linux arm64 bless took the token the second block gave back. `run`, `determinism`, `probe`, `emission`, `cache` and the rest of the net are the CI's legs after the push, by the author's word of 2026-12-11. The Linux arm64 bless, over `git archive` of `b367bbec6` with its stage 3 at the tree's key, read `emission` red on 40 programs no lane had blessed (defect 3287): 16 new cases of defect 3259, 23 package programs whose calls task 2298's R2 moved, and one case 3259 edited. It read before in four shards from 16:38:55 to 16:59:21, blessed the 40 and read after to 17:26:40, 1,170, 1,171, 1,166 and 1,163 passed, 0 failed. This Mac walks all 40 and read each green with the Linux bytes in place (17:29:48 to 17:41:38), so the files, one text on both, were merged at `39496c287`; after it `descriptors` 1,597, `records` 37, `unseen` 3 and `wholes` 1,597 read 0 failed.

Round 274, its third push, 2026-12-14: the gate judged `4477d2d71`, the round's second half merged (defects 3278, 3288, 3289, 3290, 3291, 3293, 3294 and 3295, task 3004's job and task 3007's corpus clock), in three blocks over one compiler. Block C from 00:31:53: stage 3's sources `21334bc53c82409c`, the tree's, fixpoint `s2 = s3`, the compiler's own tests 2,626 passed. Block A from 00:43:51: the seed checks of the harness's two roots, the net's own tests (841), `records` 37, `unseen` 3, `lines` 1,452 with 9 skipped, seven a package `pkg-config` does not know here and two `sys/prctl.h`, which this Mac lacks, and the `run` cases of defects 3187, 3291 and 3293, 2, 1 and 2; every one 0 failed. Block B from 00:54:17: Rebel's index check red, `rebel/examples/PACKAGES.md` not what its generator writes at its third line, defects 3289 and 3291 having moved the faces of `ui` and `net` and no lane having written the index again (defect 3297); `rebel` 22, `canonical` 2 and the site's build, 680 pages, 0 failed. Lane r-pkgindex wrote the index again over the same tree with the same compiler, 7 lines in and 6 out, read the check green and was merged at `fb8cfa45f`, its tree byte-equal to the lane's; the author's answers of that night landed at `dba790b2a`, over which `records` read 37 and the site's build 680 pages, 0 failed. The Linux arm64 bless, over `git archive` of `4477d2d71`, started at 00:39:04 beside blocks A and B and was stopped at 01:02:06 with its three stages built and no shard read, this Mac's load at 42.83 by `uptime` (the cause unread; Spotlight indexing what the container wrote into its mount is an inference); started again at 01:47:12 beside `lines` alone, it read `emission` before in four shards from 01:49:58 to 02:04:45, 1,176, 1,171, 1,167 and 1,165 passed, 0 failed, so nothing was blessed and no tracked file moved. `run`, `determinism`, `probe`, `emission` whole on the other platforms, `cache` and the rest of the net are the CI's legs after the push, by the author's word of 2026-12-11.

Round 274, its fourth push, 2026-12-14: its row is written at the close, its own commit having written none; read from the gate's files in the coordinator's scratch folder, every step under `/usr/bin/time -p` but the loads, which those files did not keep. Defects 3308 and 3309 merged after its gate and were judged by their own cases (3309: `run` of its three cases, `runtime` and `emission`, exit 0 each). Round 274, its fifth push, 2026-12-14: the gate started at 19:57:46 four at a time; a restart of the coordinator's session at about 20:17 killed it with the net's own tests unfinished and `cache` not started; both ran again from 20:21, beside `canonical`, `records`, `unseen` and `spec` after task 3171's leg moved back into `ci.yml` (two workflows and two comments of the harness), and the site's build ran beside them, five of the push's eight commits and the close's texts touching files it reads, from 20:24:17 to 20:30:36, 680 pages at exit 0. Every item passed, 0 failed; `cache`, alone, ended the gate at 20:42:32, its `real` 216.3 s against `user` and `sys` 122.3, so it waited for part of its run.

Round r-3321, 2026-12-17 to 18: defects 3321, 3322 and 3323 in one lane, its eight commits over `dc5d1f4b1`, merged with `origin/main` at `d0fe14259` (measurements 064 and 065, `docs/` alone). Stage 3 judged, `compiler/library_source.hero` having moved since the seed's refresh, its sources `594008d12a2f6146` the tree's, its emission and stage 4's the same 45,787,347 bytes by `cmp`; the seed's compiler checked the harness's two roots at exit 0. The compiler's own tests and the net's own tests first ended at once: `cp` of stage 3 over the earlier binary at `./heroes` left a file the system killed on its first run (exit 137 on `--version`, its bytes equal to stage 3's by `cmp`); removed and copied again, it ran, and they read 2,648 and 842, all passed. Gate B's first pool, started at 22:44:16, ended with the coordinating session's restart before 23:07:33 with no count line, and started again at 23:07:47 in a session of its own. That pass ran across this Mac's hibernation: on battery at 1%, it entered Low Power Sleep at 23:55:41 and woke from hibernation at 00:02:45 as its charger was attached (`pmset -g log`); another project's book build ran beside it from about 23:35 (load 74.18 at 23:37:15), and at 00:03:46 11,122 MB of swap stood in use, at 00:04:01 the load 228.85. So its real times are the night's cost, not the gate's, and the second pass's stand beside them. It read 37 suites and forms green and two red. `run` read 1,473 and 1: defect 2334's case ended at `--sanitize` with exit 124, a timeout, and read 1 and 0 alone in 93.7 s with the same judge. `records` read 36 and 1: `records/numbered` found the review's item labels, `M2` among them, in `runtime/parts/cfi.c` and `tests/harness/platform_skips.hero`. They were answered at `8c6a47908`, every label the lane had added said in plain words in 18 files, each case's line count kept so no blessed emission moved; and `unsupported` told `FLOOR` at 617 against 482, which this row's commit raises. The answers moved `runtime/` and the key: stage 3 judged again, `7054be7c6f54261f`, its emission and stage 4's the same bytes; then `run` 1,474, `emission` 4,727, `probe` 31, the net's own tests 842, `canonical` 2, `runtime` 22, `records` 37, `unseen` 3 and `spec` 42 four at a time, `cache` 10 alone and the site's build, 680 pages, every one 0 failed. No Linux bless: the lane added 11 blessed emissions and changed none, and both passes walked all 11 on this Mac, which skips none of them.

Round r-dt, 2026-12-22: M-delivered-toolchain's lanes in one round, judged in three gates over three heads. Gate A first
judged `8767d34e4` and read four reds, which lane dt-gatefix answered: defect 2355's word test finding `-Xlinker`,
`-map` and `-mmacosx-version-min=` unlisted in `link_floor.hero`; the thesis instrument reading `abort` where
`timeout` was owed; `fetch`'s proxy count, 12 against 6; and the `-O0` build clock of `latency`. Over that head, on a
still machine from 12:39:02 to 14:01:50, the timed series ran, every clock by the latency instrument (alternate pairs,
the first discarded, a run waiting more than 0.10 s past `user` and `sys` discarded) or by `/usr/bin/time -p`. Defect
3362's flush of every write costs 1.52 s per million small writes into a file and 0.31 s into a pipe, and is within
noise for whole lines and for the compiler building itself (+0.5 %). Defect 3359 on the `build` clock, panel 274's R3 on
`check`, and decision 3337 on `check`, `build` and `corpus` (`--runs 9`) all read within noise; 3337's `build` leans
slower, 6 of 7 untied pairs, median +0.4 %. The floor's own `build` kept only 2 pairs, so it is weak. Defect 3368's
constructors cost 4.2 to 5.2 microseconds to `main` where a context library is found, and 0.4 where none is, against
an A/A of -0.25 to +0.21. The `latency` suite itself runs no clock: it holds the latency ledger's newest row (taken 2026-12-14, sources
`097c3f490681c7ae`) to its pins, and read 5 passed over `ac3ef1f01` and over `027b24df0`.

Gate A ran again over `963e1668c`, dt-gatefix merged: stage 3's sources `2407a2e12a77b966`, its emission and stage 4's
48,812,610 bytes alike by `cmp`, the compiler's own tests 2,852 and the net's own tests 867, all passed. The net's own
tests ran with `HEROES_COMPILER` naming stage 3, because a first run through `./heroes` read ten reds, the wrapper's
artefact and not the compiler's. The Linux arm64 container read `emission` over the same tree, 19 red: the round's new
cases, nothing blessed for them. It blessed them and read 1,207, 1,204, 1,202 and 1,195 passed after. This Mac read the
same 19 and the 12 programs whose emission is each platform's, now `macosx27.3`, red; it skips none of the 19, so it
blessed all 31 itself, the 19 byte-equal to Linux's and the 12 to their `macosx27.2` files, and they are `ac3ef1f01`.
The refusals floor of `emission` read 70 against 49 before that commit: 19 new cases unblessed, 44 programs `--emit-c`
refuses, and 7 skipped on both platforms, `pkg-config` packages neither knows. After it the count is 51, 4 % over the
floor, so nothing was raised.

Gate B judged `ac3ef1f01`, five side by side from 15:13:16 to 17:10:56, and withheld nine suites the next head moved:
`fetch`, `cache`, `fixes`, `surface`, `spec`, `layout`, `canonical`, `order` and `unseen`. So `layout` and `surface`,
red since commits that `ac3ef1f01` already held, were found only in gate C. Every one of the 33 jobs read 0 failed. Gate C
judged `fa993e627` from 16:47:36; across the Mac's battery running out its stage 3 took 4,323.5 s of wall for 609.3 of
user. Its first reds stopped it: `layout/concat`, four `+` growing a text in a loop in `compiler/module/catalogue.hero`
and `entry_held.hero`, from `86143f9a7`; and `surface`'s hints check, whose index, written by the run with no signed log,
was refused `no_log` since panel 274's R5 (`36fc94f49`). Gate C then judged `027b24df0` from 19:55:33, those two answered
and `fetch`'s floor raised to the 145 cases its walk finds: stage 3's sources `27ee06377fa5f0fc`, its emission and stage
4's 49,082,678 bytes alike, the seed's two checks at exit 0, and `layout` 8, `surface` 506, `fetch` 147 with 0 skipped,
`records` 39, `unseen` 3, `spec` 42 and `canonical` 2, all 0 failed. Then, four at a time: the compiler's own tests
2,874 and the net's own tests 869, all passed; `run` 1/4, 2/4 and 3/4, 376, 377 and 377; `probe` 31; `check` 930,
`annotations` 1,726, `fixes` 1,275, `descriptors` and `wholes` 1,655 each, `full` 83, `control` 32, `ir` 30,
`permissive` 23, `runtime` 22, `special` 17, `lldb` 17, `emit` 14, `grammar` 12, `doc` 11, `doc_refused` 7, `order` 3,
`seed` 1 and `compat` 1; every one 0 failed, its three skips gate B's own (`run`'s defect 437 case, `compat/v0.7.0`
and `runtime/slots`). From 21:02 the battery stood at 25 % or less and nothing new started; `run 3/4`, the last job
running, ended at 21:09:27. The Mac slept at 7 % from 21:34:45 and the pool went on from 22:16:53 on the charger:
`rebel` 22 and `corpus` 71, 0 failed; the hooks' tests 320, `OK`; the site's build 680 pages and Rebel's index check
green, both at exit 0, the tree clean after them; `run` 4/4 375, 0 failed, at 22:55:58, its one skip defect 589's case, gate B's too. The coordinator's session
restarted after that with no job running, and the last two ran on 2026-12-23, alone: `latency` 5 and `cache` 10, 0 failed,
the gate ending at 01:16:01.

Six suites keep gate B's reading over `ac3ef1f01`: `emission`, `lines`, `determinism`, `warnings`, `units` and
`generated`. Between `ac3ef1f01` and `027b24df0` nothing moved in `compiler/emit/`, `compiler/ir/`, `compiler/check/` or
`runtime/` (`git diff --name-only`); inside `compiler/` only `cli/`, `fetch/` and two files of `module/` moved. Those two
change words that run only for a catalogue entry whose `sum` is `sha256-` and 64 digits, a form the head holds only in the
three 3343 cases, Rebel's registry example and the site's two package pages. Thirty programs of `tests/golden/run/`,
picked by a rule written before either side was emitted, emit byte-identical C under both heads' compilers. None of the
six reads the fixtures or `.gitattributes`, and the CI's legs run all six whole after the push. `ir`, `emit`,
`descriptors`, `wholes`, `control`, `runtime` and `latency` could have been carried and ran again, being cheap.

*Corrected 2026-12-23: seven suites kept gate B's reading and not six.* `unsupported` is the seventh, left out of the
list above and out of gate C, and its words are written in `compiler/cli/`, where sixteen files moved between the two
heads, so the reason given for the six does not hold for it. It was read over `c8d15a51d`, which differs from
`027b24df0` by this file alone, on 2026-12-23 from 02:23:23 to 02:34:07, after the push: 612 passed, 0 failed, 8
skipped, gate B's own counts; 643.0 s of wall, user 300.2, sys 201.4, beside two other lanes' jobs. The agent that
closed the round's issues found it, by looking for the log of each suite a closing text named.

The seed is not refreshed in this round. Its sources `6a6f271f7d98b0d9` are those of its refresh at `604f28486`
(2026-12-06), behind the tree on purpose, so the fixpoint is stage 3's emission against stage 4's. The compiler's own
link changed in this round: `compiler/cli/environment.hero` now reaches `hero_sys` through the platform layer. So the C
of today's sources does not link by the seed's one `clang` line: 21 undefined names of `hero_sys`, `hero_stream` and
`hero_tls`, which then need `hero_net` and `hero_time`, as lane dt-channels read them, not this gate. That is owed to
lane dt-seed-line before the next refresh.

On the Windows box, over `027b24df0`, a clone with git's defaults exits 0, its longest tracked path 226 characters. The
compiler built there reads the tree's sources `27ee06377fa5f0fc`, `run 3228` reads 2 passed, `fetch` reads 132 passed, 0
failed and 15 skipped against the floor of 145, and each of the three repaired test titles reads 1 passed. The compiler's
own tests were not read whole on Windows over this head.

The times stand under their conditions. The machine ran on battery from the afternoon; at 4 % at 17:07 the coordinator told every
lane to pause, and gate C's stage 3 over `fa993e627` ran across that. Gate B's load reached 115.18 at its end with other lanes' builds beside it. Gate C over `027b24df0` ran beside two
lanes' builds held to two at most, and on battery from 85 % at 19:21. The VS Code crash folder held 55 dumps through gate
A, the timed series and gate B. Between 19:40 and 20:06 it took 26 more, 25 naming the worktree promised-handle and one
promised-must, none naming r-dt: another session's, not the gate's. That session removed those 26 at the author's word, from
21:05:18, and the folder read 55 again at 21:07:03.

A correction of the record: `41dcce6bd` (06:31:21) writes panel 274 as *decision 3342, provisional, author ratification
pending*. The author's reading had ratified R1 to R14 eighteen minutes earlier, at `f5686f123` (06:13:30), on a line of
history `41dcce6bd` does not descend from.

Panel 249's archive (`docs/panel/249-reports/evidence.md`) packs the text of the seats' Go homes, the Go toolchain's own
files among it. The author was asked on 2026-12-22 whether to take them out and chose that they stay, so the archive is
left as the sitting wrote it.

Round r-dt-next, 2026-12-23: the second round of M-delivered-toolchain, what the lanes repaired after the first one's push.
The compiler that judged was built from the round's own earlier head and held to the seed's: the seed's chain, built
beside the pool, writes the same C as stage 3 and stage 4, sha256 `4065a5c91cae1e6e…`. A first start over `3b635f47d` was
stopped at 10:32 with one job ended, for two reds of the compiler's own tests read on the Windows box, and the Mac slept
from 09:30:04 to 10:13:48 with its lid closed, so no time of that start is kept.

Seventeen jobs were red and each was read. Forty-seven cases of the suites: 20 `emission` and 19 `run`, 2 `corpus`, 3 `records`, one of
`surface`, one of `order`, and one `run` whose twelve waits all stopped and whose median passed its 10 ms under the pool's
load, right 20 times of 20 on the Mac alone. The 19 and the 2 were one cause, a line on stderr before a sound program's own
output. No case compiled a program into another meaning. The net's own test of the MemorySanitizer leg ended at the
watchdog's limit in the pool and, run alone, showed a cause of its own, two skipped tests read as strays: a red put down to
load is run alone before it is believed. The signer's tests had been given no native library, the job's fault.

The repairs were judged by their own cases and by what they reach, in a second pass over `02bec4917`, not by the whole net again:
the compiler's own tests, the net's own, `emission`, `surface`, `corpus`, `runtime`, `records`, `spec`, `order`, `layout`,
`seed`, `annotations`, `units`, `unseen`, `canonical`, `wholes`, `descriptors`, `generated`, `full`, the signer's tests,
`cache` alone after them, and the twenty `run` cases of the first pass, each by its name. All green: the compiler's own 2,973 tests, the net's own 900, 2 of
them skipped where Apple's linker and archiver stand, the signer's 2,285, and 10,912 cases of the suites. The rest of `run`,
`check`, `warnings`, `determinism` and the other suites green over `7ea212bcd` were not run again, a choice and not a
reading. The twenty were first asked by their labels, which the net's third word does not take; it refused each as a
selection of nothing, and they were asked again.

On the Windows box, over `c4d149af8`, the compiler's own tests whole read 2,971 passed, 1 failed and 1 skipped under clang
23.1.1 with `lld-link`, 10:57:14 to 11:29:07, and the same under clang 20.1.8 with `link.exe`, 11:17:27 to 11:38:46: the
one is defect 2355's test, repaired by `95ee3a049`.

The seed is not refreshed in this round either: its refresh and defects 3399, 3411, 3413, 3414 and 3415 are the next push's.

*Corrected 2026-12-23: the row of r-dt-next says 21 defects and 6 features named in the subjects. Counted again over
`git log --format=%s c8d15a51d..02bec4917`, each number asked of GitHub for its kind: 26 defects, 24 of them the round's
own, of which 3403 and 3409 stand open, and 583 and 3124 named for their tests alone; 5 features, 1080, 3223, 3225, 3227
and 3237; 4 tasks, 810, 2084, 3158 and 3233; and decision 3337. The row stands as it was written.*

Round r-dt-close, 2026-12-24: the third of M-delivered-toolchain, what the lanes repaired after r-dt-next's push, and
the seed refreshed over it, rebuilt by the seed before it. The gate read `145d4c30a` whole: the compiler that judged it
was built from the round's earlier head, the refreshed seed's chain beside it writes the same C, sha256
`60ce25f6d3af30a4…`.

Three jobs were red and each was read alone. The net's own tests, 3 of 908: a note of the compiler had moved to another
module and the test that reads its spelling had not followed; a case may set one more variable than a test's list said;
the third counted the second again through the MemorySanitizer leg's own tests. `order`, on three walks over a map's
keys whose order nothing can observe and which did not say so. `spec`, on a comment citing a section of LLVM's document
with the sign the specification's sections are cited by. No case of a program was red: `run` 1,522, `emission` 4,850,
`determinism` 1,575, `warnings` 1,604, `check` 935, 0 failed, and no floor was told.

Three commits answer them, two on the harness and one on comments of three modules of the compiler, which moves the
tree's key. A second pass over `943a456bf` read what they reach: the stages and the fixpoint again, the seed's chain
beside them, the compiler's own tests, 2,999, and the net's own, 906 and 2 skipped, `spec` 42, `seed` 16, `unseen` 3,
`layout` 8, `annotations` 1,743, `canonical` 2, `order` 3, `records` 39, `probe` 31 and the hooks' 346, 0 failed, and
`cache` alone after them, 10. The rest of the net was not run again over the comments, a choice and not a reading.

On the Windows box, over `145d4c30a`, 60 readings asked by name, the round's cases, the emissions it blessed, `seed` and
`runtime`, under clang 20.1.8 with `link.exe` and clang 23.1.1 with `lld-link`, all green; the refreshed seed compiled
and ran under both. Beside defect 3399's cases there, defect 3439 was found: a folder that refuses new files to what is
made inside it ends a build in an internal error.

The session was stopped by its provider's limit from about 19:35 to 21:15, between the two passes, so the wall between
them is no cost of the gate.

Round r-dt-third, 2026-12-25: the fourth of M-delivered-toolchain, what the lanes repaired after r-dt-close's push, the
specification's two sentences of panels 277 and 278, and the seed refreshed over it. The gate read `4dc0bec7c` whole, in one pass:
the refreshed seed is the judge's emission, sha256 `1763fe05e78a4542…`, rebuilt by the seed before it, and the seed's own chain
writes the same C.

Eight of its 64 jobs were red, and none by an answer of the language. **What the round had moved and not blessed**: `emit`'s 13
goldens, one macro of panel 278's each, `HERO_RET_PTR` asking `void *` itself, and the emissions of two new cases. **A rule over every
file, asked for the first time since the lanes met**: two citations `spec` could not follow, one `records/citations` could not, two walks
`order` wanted marked, of which one was none, a function of the compiler named `handle_keys` read as `keys(`, so the suite asks the
whole word now; and `records/c`, which knew a header by its name alone where four modules below their program's root name theirs by its
folder, `extern "db/ledger_sqlite.h"`. **A header too many**: `runtime/parts/pour.c` read `<sys/ioctl.h>` on Darwin, where nothing of it
is used and where it reads `<net/if.h>`, so `special`'s case of defect 3236 met its planted header in the runtime. **What the push
answers**: the sittings 277 and 278, whose decisions are filed with it, and decision 3432, whose sitting 276 this tree did not hold: its
page and its historian's two reports stand here since. **The worktree's**: the site, which wants its packages and a compiler at the root.

And one red of the CI's over `4d602494d`, `fetch/kept-opens` on Darwin, its first whole reading there, the three before it cancelled:
clang killed by signal 6 as it compiled the runtime. The library that counts the compiler's opens went on to what the compiler starts, and
an arm64e program handed an arm64 library is ended by dyld at the start, reproduced on this Mac; where System Integrity Protection stands,
`/usr/bin/clang` is handed none, so this Mac never told it. The library takes itself out of the environment as it loads.

The floors it told, raised in the commit that closes it: `probe`'s compiler row, 951 seeds to 1,232 and 8,559 variants to 11,088;
`fetch`, 145 cases to 210; `order`, 145 marks to 184; `records/texts`, 99 modules of the harness to 125 and 951 of the compiler to 1,232.

A smaller pass over the round's earlier head, before the refresh, had read the compiler's own tests, 3,122, 2 failed: a list of the
emitter's modules that say `bool` lacked four, and a test of `ffi_typedef_kind.hero` wanted a second note. Each lane had run its own
cases alone, and both are rules over every file; `08e15e8bd` answers them, and this gate read 3,128, all passed.

On the Windows box, over `fa7263ce6`, whose sources are the head's but for the seed, by the round's own compiler under clang 23.1.1:
34 readings asked by name, every new case of `run`, `unsupported`, `check`, `full` and `doc_refused` and the 25 of `fetch` that read a
git source or a listing, none red; six cases skip there by their own word. The CI over `4d602494d` had seen two cases die there in
silence, defect 3319's at `-O0` and the nested callback's at `--sanitize -O0`: this round does not repair them, and the box, whose
processor has no AMX, cannot show them.

On Linux arm64, in the project's image, `4dc0bec7c` by its own seed's compiler under clang 22.1.8: 22 readings of `run`, `unsupported`,
`check`, `full`, `doc_refused` and `fetch` asked by name, none red and none skipped, defect 3327's three stacks and defect 3477's forked child
among them, which the box skips. Their emissions were read there and on the box for the first time, and told what this Mac could not:
four programs hand C a callback in the header's own integer words, `size_t` and `long long`, which one platform calls `int64_t` and the
next does not, so each platform writes its own C, as defect 2925's rule foresees. They hold three texts since, macOS's, Linux's and
Windows's, each blessed where it was run; the copies for the platforms no machine here is are those bytes, and the CI judges them.

A sentence of the record corrected: `ff8be6e02`'s body says that defects 3346 and 3347 are the compiler's halves of what it writes. No
commit of the compiler carries a half for them: the behaviour the specification now states stood already, by reading.

The disk fell by about 270 MiB a minute while the eight shards of `run` stood side by side, 26,338 MiB free at 18:28 against the 20,000
the gate stops at; the caches of idle lanes were cleared, and it went on.

And a second, of this round's own hour: `bf9c46c01`'s body says that four comments of the compiler rewritten move the C it is written into by
the line of its sources' key and no other. Read after it was committed, they move seven: the key's, and six whose text names a place of a
source by its byte, `heroes-ffi-buffer hero_proc_start arguments 13886857 13886866`, which a comment longer or shorter moves. The compiler
is the same, and the seed is not refreshed for it (`seed/README.md`).

The names were rehearsed before they were given. Cases of 32 defects stood under a letter until their defects were filed, and the
change that gives them numbers moves 340 files, so it was made first over made-up numbers in a tree of its own, and the net read
that tree. It found two faults of the program that makes it, either of which would have stopped the push with its issues already
public: 31 cases that are folders were left behind empty under their old names, which git does not see and every suite that lists cases
stops at; and the emitted C names a module without its dashes, `h_fixedbugsNNN3apointer`, a word the program did not know, in 27
files. What a number moves beyond itself was learned there too: a structural type's name in the emitted C and a text's hold a hash
of the module's name or of the text, so five emissions are blessed again, each compared by a program that asks for a one-to-one change
of hashes and for nothing else moved but, in one, a place of its source, two bytes earlier. The eight defects of the released v0.7.0 are filed last, minutes before the push.

Two things more it told. The gate's own repair of `order` had stopped it reading `m.keys()` as a walk, which its own test said and no
suite did (`4d3155572`): a repair made after the gate is read by the tests of the module it touches, and those are the net's own. And
GitHub answered 500 to one of the eight, whose number, 3484, is no issue's: `records` read every listing as cut short from then on and
skipped seven of its checks, green to whoever reads the last word alone (`f4e2dd61e`).

Round r-dt-four, 2026-12-27: the fifth of M-delivered-toolchain, over the third push's head `c6f9341b0`: what a build writes and where it
is refused on Windows (3471, 3472, 3473), what the FFI tells of a name, a handle's constant and a value C converts in silence (3468, 3469,
3506), what a report climbs by on Linux (3452, 3329, 3330), and the round's own instruments (3339, 3493, 3494, 3503, 3504, 3507, 3517).
The gate read `24d4a8bd1` whole. The seed is the third round's, not refreshed: the seed's own chain writes the C the tree's compiler
writes, sha256 `af3657767610d272…`.

Four of its 64 jobs were red, and none by an answer of the language. **A rule over every file, which each lane's own cases never ask**: the
list of the emitter's modules that say `bool` lacked two of defect 3506's, as it had lacked four in round r-dt-third. **What the round had
moved and nobody had blessed**: the fixture whose header refuses `sqrt` both ways is told of its parameter beside its result since defect
3468, and `examples/ledger`, which hands C `SQLITE_TRANSIENT`, builds that value in a static object since defect 3469. **The worktree's**:
the site, which wants its packages there; it was built over the repairs, 680 pages. No floor asked to be raised.

It was begun twice. The first, at 13:31, was stopped within a minute: a test of `compiler/cli/publish.hero` asked Windows for 17, C's
number for a name taken, where defect 3471 of this very round makes the refusal tell Windows' own, 183. No Mac could tell it, and
`24d4a8bd1` answers it.

The machine was not still. The lanes of the next round stood beside it, and the chain took 2,313.3 s where round r-dt-third's took
1,436.7: stage 2 was 758.1 s by the clock and 299.9 of the processor, and the load read 114 as the first emission ended. The two places for heavy runs and two build
slots were taken for the gate from then on, and the lanes' runs waited for its end. The times of the row are this machine's under that
load, and compare with no other row.

On the Windows box, over the same head, before the push: the compiler's own tests whole, 3,146, 1 failed, the one this Mac failed too, and
every other test the third push's CI had passed there passed again, compared by name; the round's cases by the compiler built there
from this tree, 97 passed, 0 failed, 8 skipped by their own word, defect 3327's three among them; the net's own tests, 931, 929 passed,
0 failed and 2 skipped. What this box does not read is a link by `link.exe`, which the CI's Windows uses.

The disk fell from 53,298 MiB free at 13:28 to 34,771 at 14:29; the compile caches of the trees that waited were cleared then and at
14:49, and the gate, which stops under 20,000, went on.

Round r-dt-five, 2026-12-27: the sixth of M-delivered-toolchain, over the fourth push's head `e4778a2c2`: the stacks a program's functions
run on inside C, on Windows and on Linux (3419, 3453, 3474, 3491, 3492, 3495, 3502, 3505, 3508), what C does over a callback or beside it
(3496, 3512, 3527, 3530, and 3520 but its second link on macOS), a report's names on musl (3536, 3542), what the FFI tells of a header's
`bool`, `_BitInt` and enumeration (3509, 3516, 3524, 3525, 3532), long folders and shares on Windows (3518, 3519, 3528, 3529), a forge that
does not speak version 2 of git's protocol (3510), the package index and its uploader (3513, 3514, 3515, 3534, 3537, 3538), what a build
costs (3521, 3523), and the fourth push's own red (3543). The gate read `2f204dc87` whole. The seed is the third round's, not refreshed: the seed's own chain writes
the C the tree's compiler writes, sha256 `edc9becc0a5b906c…`.

Twelve of its 64 jobs were red. **Two of their causes were the runtime's own, told by the net at levels no lane had run its cases at.** After a C jump
out of a callback, the landing in the door's switch sent the runtime's unwind on from C's stack, 23,664 bytes under the frame C jumped from
(defect 3311's case, and at `--sanitize` the fibre's), and a landing no list names left the sanitizer's shadow as a dead frame had made it
(defect 3520's); both are `2305868fb`'s. **Three were the net's readings** (`024087759`): AddressSanitizer's end in a thread that is ending
is 133 on macOS and not 134, which ten lines of C alone say too; Guard Malloc's own account of every block counted as memory the program
holds; and a count of addresses that fell, read as a leak. **Two were the compiler's own tests**, a rule over every file which each lane's
own cases never ask: eight helpers of the fetch tests read a file by `read_file` and not by the compiler's one door, and the test of a
deep link on a share asked its Windows question of a Mac (`ba2edc899`). The first was red in four jobs, since the signer and the two
generators of the index carry the compiler's modules, and it was repaired twice: `b06828bff` mended one call in each module the test
named, and `59ca303bc` the four it had left. The test names a module and not a line. **What the round had moved and nobody had blessed or
written down**: the line numbers of defect 3323's emitted C and the reason of two static rooms of defect 3518's (`01eec2bd6`), and the C of
defect 2913's case, which had been given a second call (`c0227a51b`). **The worktree's**: the site, whose pages the tree's own compiler
writes and which found none there. **The machine's**: two tests of the sweep, whose `ps` or `lsof` did not answer; the load stood at 58 beside
them, and the eight of their class passed alone three times of three. No floor asked to be raised.

Read before it began, at 20:33 by the clock: one whole build of the head, 586.5 s, whose cache the gate's stage 3 then used; the eight
cases of `fetch` nobody had run on the merged tree, 8 passed. Mended before it began, found by reading the merged tree rather than by a
suite: the floor of the runtime's own allocations, 17 to 16; a row of defect 3542 in the middle of the Windows list; eleven emissions of
defects 3520 and 3530; `link "m"` in defect 3506's case.

The machine was not still: two other sessions worked on it, and the load read 73 as the seed's second emission ended. The editor
was restarted at about 23:32, and with it ended `cache`, the last of the jobs, six minutes in, and a second pass thirteen minutes old with none of
its jobs done. That pass was begun again at 23:36 in a session of its own, which no restart of the editor's reaches, with `cache`, the site and
the hooks' tests among its jobs.

**The second pass**, over `c0227a51b`, read again whatever the repairs reach: every shard of `run` and of `emission`, the compiler's own tests and the net's, sixteen suites whole and `cache`,
the signer and the two generators of the index, the site and the hooks' tests, 35 jobs. The repairs' compiler and the one that built it write the same C, 53,833,935 bytes. One reading of them all was red, and by the
clock: defect 2334's case at `--sanitize` ran out the 600 seconds the harness gives a program (exit 124), six shards compiling side by side and the load read at 88 while that shard ran.
Alone, on the same head and by the same compiler, the case was green in 441.7 s, 275.6 of them of processor, most of it `clang` at that level; its shard was not run again whole. A case that asks 276 s of
processor under a bound of 600 s of clock is red again on the next busy machine: that is written down as owed, not repaired here.

Round r-dt-six, 2027-01-02: the seventh of M-delivered-toolchain, over the fifth push's head `aba2dae80`: a signal handler of C's that goes
on on another thread (defect 3539), a generic call inside a literal (3547), a dropped value a C handle goes with (3551), a clang that did not
start told as one that read nothing, for every program the compiler starts (3541 and 3545), the second link of a program beside three
languages on macOS (3520's last part), and the four reds the CI had read over `aba2dae80`: 3552 and 3555 on Windows, 3553 on Alpine, 3554 on
Linux x86-64.

**One suite was red, twice, for two reasons.** The net's own tests read 56 failures at 15:15, *did not start: the operating system's own
reason is 2*: `heroes test` keeps the program it runs the tests from in `build/`, and a script of the session's that kept room on the disk had
taken that folder away. Nothing of the tree was wrong; the script passes by a folder that holds a large program now, and the suite was read
again whole from 15:22. It then read **two that are true**: `tests/harness/spec_refusals.hero` and `spec_return_stops.hero` list the reasons
the runtime gives for refusing a call, and did not know the one defect 3539 had added, where the process holds more signal handlers than its
table does. `544400ea8` names it in both.
Over that commit the tests of both files were read again, those of the two that use them, and the suite `spec` whole, all green. The two files
are of the harness alone, so the compiler, its sources key and every other reading stand; the net's own tests whole over it were begun before
the push and had not ended, so the next round's row says how they read.

**One of its defects is not repaired by it.** `1f8d452ce` made defect 3555's case read the processor's clock on Windows; the case was then run
on the Windows box, beside this gate, and the landing does cost the processor there, and 8 MiB of memory for each callback passed over. The
same program costs the same over `aba2dae80`'s runtime, so the round makes nothing worse. The repair is the next round's, and the CI's
Windows leg may be red on that case until then.

The machine was not still: agents of the session worked beside the gate, each in its own tree, and the load read 50.72 at its highest.
