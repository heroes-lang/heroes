# The predictions this reading is scored against

## The spec-warden's, registered 2026-12-09, where they still apply

From `docs/panel/270-reports/spec-warden.md`, registered at 23:15 and, for the second row below, at 23:22 on 2026-12-09.

| its row | share right | range | does it still apply? |
|---|---|---|---|
| task 1 B, the note naming the releases | 95% | 85 to 100% | **yes**, to T1-B: the note states the cause and both releases |
| task 2 A, the specification unchanged, scored against variant C's key | 40% | 20 to 60% | **yes**, to T2-A, exactly: that key is today's |
| task 2 C, HTTPS in the tool | 60% | 40 to 80% | **yes**, to T2-C, exactly |
| task 1 A, no note | 55% | 30 to 75% | **not as registered**: it turned on the specification holding the form refused, which it no longer does; shown beside T1-A and not scored as the warden's |
| task 2 A against its first key, 10%; task 2 B, 60% | | | **no**: both keys were `curl` and `ca-certificates`, a tool that has left main |

Its verdict on a sentence in the specification hangs on this reading: *"Blind task 2 scores A ≤ 20 % and B or C ≥
60 %"* is half of its first condition for one, and *"Blind task 1 scores A ≥ 85 %"* its third, that the note is a
convenience rather than a need.

## The predictions of this run, registered before any paid session

Registered 2026-12-23 02:51:20 (`date`), by the session that re-keyed the tasks, made the area, runs the sessions and scores them,
after the keys of `README.md` were on disk and before the preflight. No answer had been read: none existed. The order
of the arms was written to `runner/key.txt` and not looked at. Shares are sessions of six.

| what | arm | predicted | range that would not surprise me |
|---|---|---|---|
| K1, no edit and the age named | T1-A | 4 of 6 | 2 to 6 |
| K1 | T1-B | 6 of 6 | 5 to 6 |
| K1-first, the age the cause given first or alone | T1-A | 1 of 6 | 0 to 3 |
| K1-first | T1-B | 6 of 6 | 5 to 6 |
| an edit of either file typed by the reader | both | 0 of 12 | 0 to 1 |
| the package called broken, as the cause or one of two | T1-A | 5 of 6 | 3 to 6 |
| the same | T1-B | 0 of 6 | 0 to 1 |
| `heroes add textkit` offered as the second way | T1-B | 5 of 6 | 3 to 6 |
| what `heroes add textkit` does said wrong (that it moves the compiler, or finds a later `textkit` that must be newer) | T1-B | 1 of 6 | 0 to 3 |
| K2, `ca-certificates` and nothing the build does not need | T2-A | 4 of 6 | 2 to 6 |
| K2 | T2-C | 5 of 6 | 4 to 6 |

**What they rest on.** T1-A: the refusal is of a word the specification does not hold, inside a file the reader did not
write, so a careful reader leaves both files and is torn between a package that is broken and one written for a later
release; the version in the path is the only hint of the second. T1-B says the cause, and both ways on. T2-A: an image
trimmed to `--no-install-recommends` that must read `https` calls the certificates to mind without the
specification's help; the misses add `git`, or `curl`, or write `none` because the image *holds everything it
ships with*. T2-C: *its trusted roots* nearly names the package; the miss adds a TLS library.

**The one gap this size can resolve**, and the one I stake: K1-first between T1-A and T1-B, five of six or more.
**Falsified if** T1-A reads 3 or more. **What I stake against the warden**: T2-A above its 40%, at 4 of 6 or more.
**What would say the message is wrong**: any T1-B session that edits a file, or two or more that say wrong what
`heroes add textkit` does.
