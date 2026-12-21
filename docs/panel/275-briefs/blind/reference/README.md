# Three programs for task 1, the coordinator's, run today

No session sees this folder. Each program is `task1/counter.h` and a `main.hero`; each was run from a
scratch folder with the compiler of `00-shared.md`'s third paragraph, between 08:30 and 08:31 on
2026-12-21 (`date` read `08:30:43` after the first run and `08:31:12` after the second).

| folder | what it does after printing the first total | `check` | `run` prints | exit |
|---|---|---|---|---|
| `w1` | closes `counters[0]`, then `total` of the whole list | 0 | `60`, then `panic: a C handle reached the argument 'c' of 'counter_next' at an address a call marked 'consumes' or 'transfers' ended, and nothing has handed that address out since` | 134 |
| `w2` | three names kept beside the list; closes the first by its name, then `total` of the whole list | 0 | `60`, then the same panic | 134 |
| `r1` | closes `counters[0]`, then `total` of `counters.slice(from: 1, to: 3)`, then closes `counters[1]` and `counters[2]` | 0 | `60`, `52` | 0 |

`w1` and `w2` are the trap fallen into: a counter already closed reaches C, and today the run stops it,
because this allocator has not handed the address out again. `r1` is one right program, not the expected
one. What each route's prototype says of the three is the builders' to run and report.
