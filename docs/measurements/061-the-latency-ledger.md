# 061: the latency ledger, one row per reading of the clocks on a still machine

**A dated record, append-only** (`.claude/rules/records.md` § A record is
never rewritten): one row per reading of the latencies CLAUDE.md
§ Verification says the compiler may not lose, taken at the opening of
M-latency-ceiling (2026-10-30) and at every milestone close from its own on,
by the instrument `tests/harness/latency.hero`, whose word `record` appends
the row and prints the pins. A row is never rewritten; a reading since
falsified is answered by a later row. And a comparison across rows is a
comparison across dates, which Goose's benchmark notes, read 2026-10-25 for
the milestone's page, say is not a measurement: a breach of the ceiling is
declared by the instrument's word `compare`, two compilers alternated in one
sitting, and never by two rows of this table.

**What enforces it is not this file.** `tests/harness/suite_latency.hero`
pins the newest row's day, sources key and three bests, and the `latency`
suite of the net reads this table back on every run: a row appended and not
pinned, a pin moved and no row, or a row that reader cannot parse is red.
The suite runs no clock. The numbers are taken by `heroes run
tests/harness/latency.hero -- record <compiler>`, from the repository's root,
with the machine still and nothing else running (CLAUDE.md § Verification):
N runs per clock, the first discarded, a run whose `real` stands more than
0.1 s above `user` plus `sys` discarded as waiting, the best of what is left
the number and its spread the noise; `tests/harness/latency_clock.hero` is
the rule, with the tests that hold it.

**The columns.** `taken` the day; `tree` the commit `git rev-parse
--short=9 HEAD` names; `sources` the second line of the compiler's
`--version`, the key of what it was compiled from (panel 222); `check`,
`seed` and `build` the best `real` in seconds of `heroes check
selfhost/main.hero`, of `clang -I runtime seed/heroes.c runtime/runtime.c`
and of `heroes build selfhost/main.hero` with the cache warm, each with its
`spread` beside it, the worst kept run less the best, and `kept` the runs
kept of the runs made; `load` the one-minute load average before and after
the reading; `toolchain` clang's first line, the operating system and the
machine; `note` what the reading was taken for. The reader finds a column by
its name, so a column entering after `note` moves nothing: the one for
`heroes check` on a program that uses packages enters when such a program
exists (row 76 of the chain).

**Since 2026-12-03 the compiler's directory is `compiler/`**
(M-compiler-layout step 5), so the two clocks above time `heroes check
compiler/main.hero` and `heroes build compiler/main.hero`, as
`tests/harness/latency_runs.hero` spells them; every row before that day
timed the same compiler under its old name, `selfhost/main.hero`.

**Since 2026-12-21 `build` compiles at `-O2` where no level is asked**
(feature 1080, panel 270's R6), so the build clock spells the level every
row below timed, `heroes build compiler/main.hero -O0`, as
`tests/harness/latency_runs.hero` spells it: a clock following the default
would read the level's move as a slower compiler. Added 2026-12-22, the
round gate of M-delivered-toolchain having found the instrument's own test
and this prose behind the clock.

| taken | tree | sources | check | check spread | check kept | seed | seed spread | seed kept | build | build spread | build kept | load | toolchain | note |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2026-10-30 | ccdf13f53 | 23825438285ee301 | 6.81 | 0.14 | 4/5 | 8.18 | 0.05 | 4/5 | 37.25 | 0.22 | 4/5 | 3.13 then 3.55 | Apple clang version 21.0.0 (clang-2100.3.34.2), macOS 27.0.1, Mac15,13 | the opening, by the instrument |
| 2026-11-01 | fe6903aaf | 0939902c3b85306c | 6.91 | 0.06 | 6/7 | 8.18 | 0.21 | 6/7 | 37.20 | 0.14 | 6/7 | 3.91 then 2.09 | Apple clang version 21.0.0 (clang-2100.3.34.2), macOS 27.0.1, Mac15,13 | M-latency-ceiling's close |
| 2026-11-01 | aa196c4cd | 200a93d749fe1443 | 6.98 | 0.05 | 6/7 | 8.24 | 0.20 | 6/7 | 37.58 | 0.08 | 6/7 | 2.28 then 1.79 | Apple clang version 21.0.0 (clang-2100.3.34.2), macOS 27.0.1, Mac15,13 | M-latency-ceiling's tag, after panel 233's route landed (defect 2278) |
| 2026-11-09 | 0ef1321ad | 7273148d6736fed6 | 8.10 | 0.09 | 6/7 | 9.32 | 0.22 | 6/7 | 44.68 | 0.00 | 1/7 | 3.44 then 2.47 | Apple clang version 21.0.0 (clang-2100.4.1.1), macOS 27.2, Mac15,13 | M-package-manager |
| 2026-12-02 | 31c25eb40 | 38cb428b4fa4c110 | 11.16 | 0.21 | 6/7 | 11.15 | 0.10 | 6/7 | 59.99 | 0.45 | 6/7 | 1.69 then 1.78 | Apple clang version 21.0.0 (clang-2100.4.1.1), macOS 27.2.1, Mac15,13 | M-rebel-library |
| 2026-12-03 | f4b5f93e7 | 6b0849574984312f | 11.23 | 0.06 | 6/7 | 11.66 | 0.26 | 6/7 | 59.92 | 0.35 | 6/7 | 3.22 then 2.19 | Apple clang version 21.0.0 (clang-2100.4.1.1), macOS 27.2.1, Mac15,13 | M-compiler-layout, on the release v0.7.0; SubmitDiagInfo at one core throughout |
| 2026-12-14 | 20455a3e0 | 097c3f490681c7ae | 12.90 | 0.05 | 6/7 | 11.66 | 0.10 | 6/7 | 69.00 | 0.20 | 6/7 | 1.84 then 1.73 | Apple clang version 21.0.0 (clang-2100.4.1.1), macOS 27.2.1, Mac15,13 | M-homed-issues |
