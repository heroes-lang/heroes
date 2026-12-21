# Panel 275, the builder of route A's census (read `00-shared.md` first)

You are no seat and give no verdict. design.md Part 8 wart 20 says *the affine handle is owed a priced
count*, and no count of it was found (00-shared § 2, its last sentences): you count it. Your copy is
`.claude/worktrees/275-build-affine/` and your report
`.claude/worktrees/panel-275/docs/panel/275-reports/build-affine.md` (00-shared § 6: the copy, the three
stages, the shared machine, no paid run, no credential).

## What you build: a detector, not a language

Route A of 00-shared § 4 says a value that reaches a handle is moved and never copied. Its price is the
number of correct programs that copy one today. So build, in your copy, a checker pass that REPORTS every
place a value reaching a handle is copied, under a provisional code, and nothing more: no move semantics,
no new syntax, no lowering change.

1. **Start from the checker that already refuses a kind's copies**, `compiler/check/lock_copies.hero` (345
   lines, panel 215's R2): its header, lines 5 to 13, enumerates the copy shapes of a kind never copied
   and what stays allowed. Say what your detector is as a difference from it: the kind (a handle and not a
   lock), and what handles add that locks did not need (a `T?`, a map, a `for` binding, a mailbox message,
   the program's own `consumes` functions).
2. **A value reaches a handle** when it is one, or a record, an array, a map or a `T?` holding one. For
   the census a handle is what a group declares, the predicate `compiler/check/handle_built.hero`,
   `acquiring.hero` and `releasers.hero` already use: find it and use it, do not write a second.
   **`(thread T)` and `(mailbox T)` are counted apart** (00-shared's Q0): the spec calls a thread a handle
   and § 11 makes its copies legal, so report the copies of those two kinds as their own count, never
   mixed into the first.
3. **Report two counts apart**, because route A has two readings and the sitting needs both:
   - **A-strict**: every copy is refused;
   - **A-move**: a copy whose source is never read again on any path is a move and is accepted, and a
     by-value argument is a lend and is accepted; only a copy whose source is read again is refused.
   Where telling them apart needs the flow walk, `compiler/check/moved_walk.hero` is the one that exists.
4. **The census** (00-shared § 5, its blind set counted), trunk's stage 3 against the detector, over every
   tracked `.hero`: each file the detector reports in, by root, under each reading. Library and nested
   modules are read through the roots that reach them; for `examples/`, `rebel/examples/` and
   `rebel/library/0.1.0/files/` every report by line, with the shape it is (a list of handles, a handle
   kept in a record and beside it, a helper handed one, a loop over them, a struct of handles handed to
   C).
5. **The four cases of 00-shared § 2's table, the critic's `==` shape and the ten goldens of its next
   paragraph**: say which the detector reports, at which line, under each reading. And the two counted
   programs of 00-shared's Q3, which A is expected to leave alone: say whether it does.
6. **What the detector cannot judge of route A's text.** The draft also says *a lent one is not stored,
   returned or ended*, and is silent on an array literal handed straight to a parameter. Say which of
   those the detector sees. The blind reading scores model-written programs with your detector
   (`llm-ergonomist.md`), so run `.claude/worktrees/panel-275/docs/panel/275-briefs/blind/reference/` (the
   three programs there, copied into your own folder first) through it and report each verdict under each
   reading.
7. **What a full route A would still need that the detector does not have**, as a list with the files it
   would touch: you have just read them.

## What you do not do

No verdict on whether A should land; no edit outside your copy; no census of routes E or K, the
compiler-engineer's. If the detector cannot be built in the time a seat has, write what you have, the
constructs it reaches, and its counts as a lower bound in those words.
