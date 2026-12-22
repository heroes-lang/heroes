# Panel 275, blind reading, task 1 scored (2026-12-22; `date` read 06:37:59 CET, just after the first writing)

## What was scored

48 sessions, 12 per arm, each asked to write a program over `counter.h` that prints 60, then 52
(the total of three counters, then of the two left after the first is closed). The 13th row of arm S
in `task1.tsv` is the preflight, which wrote no program.

## How

`score1.py` (this folder), run at 06:32:34 under `../noexc/noexc` (no crash dump), with
`heroes-3` (trunk, `sources 7054be7c6f54261f`, arm S), `heroes-p3` (`68c357c3443f0f2a`, E-live,
E-scope, K), `heroes-proto` (`7ce2dd8f34116d35`, A-move, A-strict) and `heroes-a7`
(`41f13c6b494c2fa0`, arm A's text): each program `check --brief` by all four; where the trunk accepts,
built and run under `timeout 10`; `right` is exit 0 and the integers 60, 52. Output: `task1.tsv`,
`score1.out`. Then, for the twelve programs the trunk refused with `lent_shape`, the trunk's certain
fixes applied (`check --apply`, into `w1fix/`), each re-judged and run.

## No reader of any arm fell in

`fell in` (a panic, or a nonzero exit after 60) is 0 in every arm: 41 programs the trunk builds, 41 at
exit 0 printing 60 and 52. Task 1 does not separate the arms on safety; it separates them on what each
rule costs a writer.

## Each arm against its own judge

| arm, judge | accepted first try, and right | refused | refused programs that run right once the refusal's cause is gone |
|---|---|---|---|
| S, trunk | 10 of 12 | 2, `lent_shape` | 2 of 2 after the certain fix (one line, `lent` deleted) |
| A, `heroes-a7` | 3 of 12 | 9, `lent_shape` (and 1 of them `handle_copied` as well) | 8 of 9 after the certain fix; 1 (`9a9f1d9f`) stays refused, `handle_copied` |
| E, E-live | 1 of 12 | 11: 10 `copy_read_after_end`, 1 `lent_shape` | the 10 run right at exit 0 under the trunk |
| E, E-scope | 0 of 12 | 12, `copy_bound_at_end` | the 11 the trunk builds run right |
| K, K | 11 of 12 | 1, `builtin_name_taken` (`all` as a name; no handle rule) | - |

Under the other arms' judges, for scale: `heroes-a7` refuses with `handle_copied` 10 of S's 12, 11 of
E's and 9 of K's (counted at 06:37:59 from `task1.tsv`'s `ajudge` column); the builder's detector, A-move, refuses all but A's three right programs
(`task1.tsv`).

## Two findings that are about the texts, not the readers

1. **Arm A's text leads to `lent` on a handle.** A's diff adds to the parameter rule (`A.spec.md:324`)
   *"or a lend of what is never copied (section 3)"*. `lent` on an extern's handle parameter is refused
   by the trunk's `lent_shape` (*"`c` is a handle, the pointer itself, which C receives by value, so
   nothing is lent"*, fix certain: delete `lent`), and `heroes-a7` keeps that rule. Programs carrying it,
   by arm: A 9 of 12, S 2, E 1, K 0. The refusal is at `check` with a certain fix, so nothing goes out
   silent; it is a first try lost.
2. **E's text leaves open whether a built-in's result is a copy; the prototype says yes.** E's clause
   (`E.spec.md:497`) makes reading *"what a function of the program handed it gave back"* after the
   ending call a compile error. 11 of E's 12 programs bind `rest = counters.slice(from: 1, ...)`
   before closing `counters[0]`; `heroes-p3` counts `slice`'s result a copy (`[returned]`) and refuses
   10 of them, which run right; the one program without `slice` (`9d313369`) is the one E-live accepts.
   Whether the library's `slice` is *a function of the program* is the text's open point; a judge built
   to E's letter either way is unbuilt here.

## What the readers said they chose (read 2026-12-22, `date` 07:01:33 CET)

Read with `grep` from each answer's `## choice_points` section (`275-blind/out/<folder>/answer.md`),
the coordinator knowing the key.

- **Arm A, `lent`**: all nine readers whose program carries `lent` name it as a choice point, and those
  who give a reason (11a140c8, 7b6df738, 7e356b40, 9a9f1d9f, fda4d816) give one reason: § 13's
  existing *"is taken to keep what it is handed unless declared `lent`"* and *"a lend reaches only one
  so declared"*, read with A's added sentence that what a function binds from what it was lent is lent
  too, so the `c` of `total`'s `for` seemed a lend that only a `lent` parameter may take. The text never
  says that a handle lent reaches an `extern`'s unmarked parameter, which `heroes-a7` allows; the
  restriction that refuses `lent` on a handle (§ 13, *"a group's record that is no handle, declared
  `lent` without `@`"*) stands in another paragraph.
- **Arm E, `slice`**: the eleven readers who use it say they took the slice **before** closing
  `counters[0]` on purpose, to obey E's clause (02ba99b3, 1be6655b, 35106a68, 3df22870, 7b009296,
  855da0d6 among them): reading the list after the close would be *"a value built holding"* the ended
  handle, the slice taken before holds no ended counter. None reads `slice`'s result as *"what a function
  of the program handed it gave back"*; `heroes-p3` does.

## Unrun

- A judge of E's letter with `slice` read as not a function of the program.
- No test of significance; twelve an arm.
