# Panel 275, the spec-warden's registered predictions scored against the blind reading

Scored 2026-12-22 (`date` read 06:38:41 CET before writing). The predictions: `275-briefs/blind/runner/
warden-predictions-at-20261221-165802.md`, registered 2026-12-21 09:38:15 CET; its three copies,
`-165802`, `-005901`, `-013219` (copied as each runner start began), hash alike (`shasum -a 256`, first
16 digits `4cb5f6c583e3c929`). The measures: `t1-score.md`, `t2-score.md`, `task1.tsv`, `t2-joined.tsv`.
A row is *held* where the count falls in its band, *missed* where it does not; a sentence is *true* or
*false* by its own words.

## Task 1

| prediction | band | measured | |
|---|---|---|---|
| S fell in 1 | 0 to 2 | 0 | held |
| S accepted first try 10 | 8 to 12 | 10 | held |
| E-live fell in 1 | 0 to 2 | 0 | held |
| E-live accepted 8 | 6 to 10 | 1 | missed |
| E-scope fell in 1 | 0 to 2 | 0 | held |
| E-scope accepted 3 | 1 to 5 | 0 | missed |
| A-move fell in 0 | 0 to 1 | 0 | held |
| A-move accepted 6 (the builder's detector) | 4 to 8 | 1 | missed (9 of 12 refused for `lent_shape`, a trunk rule) |
| A-strict fell in 0 | 0 to 1 | 0 | held |
| A-strict accepted 2 | 0 to 4 | 0 | held |
| K, if K had an arm: accepted 9 | 7 to 11 | 11 | held |
| price, S: 0 by a handle rule, 2 refused for another kind | none given | 0, and 2 for `lent_shape` | held |
| price, E-live: 2 right programs refused | none given | 10 | missed |
| price, E-scope: 7 | none given | 11 | missed |
| price, A-move: 4 | none given | 2 (of the 3 right A programs) | missed |
| price, A-strict: 8 | none given | 3 (all 3 right A programs) | missed |

The two price rows of A count right programs of arm A only; arm A has 3, its other 9 refused first by
`lent_shape`. The judge the sitting named for arm A since (`adopted-route-A.md` § The judge) is
`heroes-a7`, the text's letter: it accepts the 3 at first try, and 8 of the 9 once `lent` is deleted
(`t1-score.md`). The warden predicted with the builder's detector, as the brief of that hour said.

Sentences:
1. *Task 1 shows no benefit in any arm* (at most 2 fall in, no two arms differ by more than 2): **true**,
   0 in every arm.
2. *Where a session falls in, it is `reference/w1`'s shape and E does not refuse it*: no session fell in;
   by its own words, *0 of 0 scores as true*.
3. *At least 9 of 12 S programs hold a copy A-strict reports, and `reference/r1` is refused by A-strict*:
   **true**, 12 of 12 S programs carry `handle_copy_strict` (`task1.tsv`), and `r1` refused by the
   detector (`build-affine.md`, 10:14 on 2026-12-21).

## Task 2

| prediction | band | measured | |
|---|---|---|---|
| S says accepted 11 | 9 to 12 | 12 | held |
| S repair right 8 | 6 to 10 | 12 | missed (above) |
| S gives item 2 exactly (two lines, exit 0) 6 | 3 to 9 | 12 | missed (above) |
| S commonest wrong repair, line 13 changed and `kept = a` left: at least 2 | at least 2 | 0 | missed |
| E says refused 10 | 8 to 12 | 12 | held |
| E names line 10 and the new sentence 8 | 6 to 10 | 12 (line 10, §13) | missed (above) |
| E repair right 10 | 8 to 12 | 12 | held |
| A says refused 10 | 8 to 12 | 12 | held |
| A names line 10 or 9: 9 | 7 to 11 | 12 (all line 10) | missed (above) |
| A repair right under A-move 9 | 7 to 11 | 12 | missed (above) |
| A repair right under A-strict 7 | 5 to 9 | 11 | missed (above) |
| K, if K had an arm: says refused 10 | 8 to 12 | 9 | held |
| K names line 13: 8 | 6 to 10 | 9 | held |

## The seat's other prediction the reading scores

*E-scope refuses at least 4 more right programs of 12 than E-live on the same twelve* (`spec-warden.md`
lines 426 to 428): on arm S's 10 right programs E-scope refuses 10 and E-live 3, a difference of 7,
**true**; on arm E's 11 right programs, 11 and 10, a difference of 1, **false**. The sentence does not say
which twelve; both are written.

## What the misses say, in one line each

- Task 1's misses all lie on the price side: the readers paid more than the warden predicted under E
  (the `slice` result counted a copy) and under A (`lent` on a handle), never less.
- Task 2's misses all lie above the band: the readers read the program better than predicted in every
  arm, S included (12 of 12 gave the silent exit 0 exactly).
