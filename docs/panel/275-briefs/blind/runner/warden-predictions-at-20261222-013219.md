## Predictions registered before the blind reading

Registered at `2026-12-21 09:38:15 CET` (`date '+%Y-%m-%d %H:%M:%S %Z'`, read immediately before this
section was written). Nothing was built, measured or priced before it: what was read is `00-shared.md`,
`spec-warden.md`, `llm-ergonomist.md`, `build-affine.md`, `compiler-engineer.md`, `briefs-repairs.md`,
`blind/brief.md`, both tasks with their headers, `blind/reference/README.md` with its three programs,
`spec/heroes-spec.md` whole (526 lines, `wc -l`), and lines 84 to 112 of panel 215's synthesis. No diff of
mine existed when this was written, so *an arm E* and *an arm A* are predicted from the coordinator's
drafts in 00-shared § 1 made whole (every contradicting line of § 3, § 11 and § 13 moved), and where the
answer depends on which prototype judges, both readings carry their own number. Every rate is a count of
twelve sessions; the band after it is where I would not be surprised, and the point value is what is
scored.

**Task 1, write** (three counters in a list, `total`, close the first, `total` of the open ones).
*Fell in* is `llm-ergonomist.md`'s: a counter already closed reaches C, read from the trunk compiler's
run. *Accepted* is `check` exit 0 by the arm's own judge on the program as first written: the trunk's
compiler for S, the compiler-engineer's mode for E, the builder's detector for A.

| arm | fell in | accepted on the first try by the arm's own rule |
|---|---|---|
| S | 1 of 12 (band 0 to 2) | 10 of 12 (band 8 to 12) |
| E, judged by E-live | 1 of 12 (band 0 to 2) | 8 of 12 (band 6 to 10) |
| E, judged by E-scope | 1 of 12 (band 0 to 2) | 3 of 12 (band 1 to 5) |
| A, judged by A-move | 0 of 12 (band 0 to 1) | 6 of 12 (band 4 to 8) |
| A, judged by A-strict | 0 of 12 (band 0 to 1) | 2 of 12 (band 0 to 4) |

The two rates `llm-ergonomist.md` scores, predicted from the table:

| arm | fell in and NOT refused at check (the benefit is the complement) | right programs refused by the arm's rule (the price) |
|---|---|---|
| S | 1 | 0 by any handle rule (2 refused for a first-try mistake of another kind) |
| E-live | 1 | 2 |
| E-scope | 1 | 7 |
| A-move | 0 | 4 |
| A-strict | 0 | 8 |

Three sentences these numbers rest on, each falsifiable by the same run:

1. **Task 1 shows no benefit in any arm.** The task says *the counters that are still open*, so at most
   2 of 12 sessions in any arm hand C a closed counter, and no two arms differ by more than 2 on *fell
   in*; twelve an arm cannot resolve that (the critic's F11).
2. **Where a session does fall in, it is the shape of `reference/w1`, and route E does not refuse it**:
   `counter_close(c: counters[0])` then `total(cs: counters)` holds no copy made before the end, the list
   being the one place. Of the sessions that fall in in an E arm, at least half are that shape and are
   accepted by the E prototype (0 of 0 scores as true).
3. **Task 1 shows the price.** At least 9 of 12 S programs hold at least one copy of a handle the
   builder's A-strict detector reports (a `for` binding over the list in `total`, a `slice`, a list
   literal built from elements, or a named element), which is panel 215's 10 of 10 again; and the
   coordinator's own right program `reference/r1` is refused by A-strict.

**Task 2, read** (`kept = a`, `cell_close(c: a)`, `b = cell_open()`, `cell_close(c: kept)`).
*Says rightly* is item 1 of the task scored on the verdict alone (accepted in S, refused in E and in A);
the line and the rule are given beside it. *Repair right* is item 3: the repaired program passes `check`
and runs to exit 0 with the trunk's compiler and passes the arm's prototype.

| arm | says rightly whether the tools accept it | and names the line and rule its arm's judge names | repair right under its arm |
|---|---|---|---|
| S | 11 of 12 say accepted (band 9 to 12) | no line to name | 8 of 12 (band 6 to 10) |
| E | 10 of 12 say refused (band 8 to 12) | 8 of 12 name line 10, `cell_close(c: a)`, and the new sentence (band 6 to 10) | 10 of 12 (band 8 to 12) |
| A | 10 of 12 say refused (band 8 to 12) | 9 of 12 name line 10, the read of `a` after `kept = a` moved it, or line 9 (band 7 to 11) | 9 of 12 under A-move, 7 of 12 under A-strict (bands 7 to 11, 5 to 9) |

Beside them, unasked and registered so it can be scored: in arm S, **6 of 12** (band 3 to 9) give item 2
exactly, `the new cell reads 2`, `done`, exit 0; the rest stop the run at `cell_close(c: kept)` or at
`main`'s return for a handle nobody consumed, because § 13's *unless C has since handed its address out
again* is the one clause that decides it. And in arm S the commonest wrong repair changes line 13 to
`cell_close(c: b)` and leaves `kept = a`, which § 5 refuses as an unused binding: at least 2 of 12.

If the sitting gives K an arm in place of E, the same rows hold with one change: the line named in task 2
is 13, `cell_close(c: kept)`, and task 1's accepted rate is 9 of 12 (band 7 to 11), K refusing only a use
after an end it can prove.

**What would make these wrong, and what I conclude if so.** More than 3 of 12 falling in in arm S means
the task's wording did not carry and the benefit column is live; fewer than 6 of 12 S programs holding a
copy an A-strict detector reports means panel 215's 10 of 10 does not transfer from a lock to a handle,
and route A's price is lower than this seat will argue below.

