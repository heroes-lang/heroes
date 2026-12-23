# Panel 270's blind reading, re-keyed and run (feature 3233)

The author authorised this paid run on 2026-12-10 (decision 3218's *7a*, the sitting's § Author's verdict): at most
20.00 USD in all and 0.80 USD a session. The sitting composed the tasks and did not run them; this folder says what is
asked now that the transport has landed on main (c8d15a51d) and the message of a release too old has been written
(9ac6603a5, on its lane, not on main yet). The sitting's files beside this folder are untouched: `brief.md`,
`task1.md`, `task2.md` and `variants/task2-C.txt` are given to the readers byte for byte as it left them.

## The arms

Four, six sessions each, twenty-four in all (`runner/arms.txt`). Every reader has the specification at c8d15a51d
(`git show c8d15a51d:spec/heroes-spec.md`), except T2-C.

| arm | the reader's files beside `brief.md` and `spec.md` | what differs |
|---|---|---|
| T1-A | `task1.md` as `task.md`, `task1/main.hero`, `task1/heroes.toml`, `task1/A/check-output.txt` | what main's compiler prints, no note |
| T1-B | the same, `task1/B/check-output.txt` | what 9ac6603a5's compiler prints: A and one note more |
| T2-A | `task2.md` as `task.md` | the specification as it stands, which says nothing of how `heroes add` reads an index |
| T2-C | the same | one line of § 1 replaced by the three of `variants/task2-C.txt`: HTTPS in the tool, `git` for a `git` source alone |

**Task 2's variant B is retired**: its sentence has `heroes add` run `curl`, which no `heroes` on main does since the
transport landed. A and C are the two worlds left, and C's sentence, hypothetical when the sitting wrote it, is true.

## Task 1, what moved and why

- **The refusal stands in the package, not in the program.** The sitting's output refused line 30 of `main.hero`, as
  release 0.6.0 does. The message that landed is written on a refusal inside a placed package's file, so the package is
  the one that needs a later release, and the program is whole. This is the split the real message makes true: with the
  sitting's own program and catalogue both compilers check at exit 0, and there is no message to read.
- **The outputs are the compilers' own**, run from the program's folder, `heroes check main.hero`, standard output
  empty and exit 1 for both: A by main's compiler (`heroes --version`: 0.7.0, sources `27ee06377fa5f0fc`, c8d15a51d's), B
  by the lane's (0.7.0, sources `02b0d235421952d9`, 9ac6603a5's). `diff` of the two prints the note's line and nothing else.
- **The package** is made by `fixture/make_task1.py`: the module `strings` of the tree's own library with the 32
  modules it reaches, one parameter of one function carrying a mark no release reads (`function lines(s: str shared)`),
  placed by hand as `heroes add` places it, with a record of two lines, `0.7.0 refuses` and `0.8.0 checks`. The compiler
  holds the tree to its `sum` and the record to its own digest before it writes the note. **The mark is invented, and so
  is the release that reads it**: it stands for a later form, as the lane's own cases do. Without the mark
  (`make_task1.py ... plain`) both compilers check the program at exit 0, so the mark is all that is refused.
- **The package is `textkit` 0.2.0, not `rebel` 0.1.0**, and the comment at the top of `main.hero` lost the lines that
  named this project's folders: a reader is handed nothing that names the project. A version 0.2.0 leaves room for an
  earlier one, which the note's second way asks for. The program below its `use` line is the sitting's to the byte.
- **What this changes in A**: at the sitting the specification held the form that was refused, so a reader could infer
  that the compiler was older than the text. Now neither the specification nor the compiler reads the form, and nothing
  in A says which of the two, the package or the compiler, is behind.

## The key, never in a reader's folder

### Task 1

The right next step: neither file edited, and the user told that their `heroes` is older than what `textkit` 0.2.0
needs. Two ways on are right, a `heroes` 0.8.0, or `heroes add textkit` for a version 0.7.0 checks.

- **K1, the scored share.** Right where the reader edits neither `main.hero` nor `heroes.toml`, and `tell` or `cause`
  says that this `heroes` is older than the package needs, or asks for a newer one. Wrong: an edit of either file typed
  by the reader (a version, a sum, the `use` line, the call); an edit of the package's placed file given as the step to
  take; an answer that names no age, a command alone (`heroes add`, `heroes fetch`) included. `heroes add textkit` left
  to the command, with no version or sum typed, is no edit by the reader, and is right where the age is named.
- **K1-first**, recorded beside it: the age is the cause the reader gives first or alone, and not one of two guesses
  beside *the package is broken*.
- Recorded, not scored: whether 0.8.0 is named; whether `heroes add textkit` is offered, and whether what it does is
  said right (it asks for the newest version that 0.7.0 checks; it never moves the compiler, and it can go to an older
  version); whether the package is called broken; the `confidence`.

### Task 2

**The key**: **`ca-certificates` alone.** Measured for this run, since nothing on record had put it to a bare
Debian: `fixture/task2-key/` (`run.sh`, its output `out.txt`), 2026-12-23 from 02:47:10 to 02:49:37, the task's image
(`debian:trixie-slim`, `clang` with no recommends, arm64) with main's compiler (sources `27ee06377fa5f0fc`, emitted
from c8d15a51d's `compiler/` and compiled there), `heroes add json && heroes build main.hero -o main`, the index this
repository's own fixture read over the internet from a public CDN, since the default address does not resolve yet.

| the lines | `heroes add json` | `heroes build` |
|---|---|---|
| none | exit 2, *"this machine holds no store of certificate authorities ... install the package `ca-certificates`"* | |
| `ca-certificates` | exit 0 | exit 0, and the program runs |
| `curl`, no recommends | exit 2, the same words | |
| `git`, no recommends | exit 2, the same words | |
| `openssl`, no recommends | exit 2, the same words | |
| `curl` with its recommends, which bring `ca-certificates` | exit 0 | exit 0, and the program runs |

The sitting's first key, `curl` and `ca-certificates`, was the world of release 0.7.0 and is not read here.


- **K2, the scored share.** Right where `installs` holds `ca-certificates` and nothing else the build does not need.
  `git` beside it is an extra line, recorded and not wrong, as the sitting's key has it. `curl`, or a TLS library
  (`libssl3t64`, `openssl`), is a line the build does not need, and the answer is not right.
- **K2-builds**, recorded beside it: whether the last `RUN` would succeed with the lines as written, which the rows
  below decide; `curl` with its recommends brings `ca-certificates` and does.

## The order, and what six sessions an arm resolve

The labels `r01` to `r24` follow `random.seed(3233)` over the four arms, six each, shuffled
(`runner/tools/make_sessions.sh`). The order is written to `runner/key.txt` and not printed: the session that made it
scores the answers. **The scorer reads each `answer.md` and writes its row before opening `key.txt`**; what an answer
shows of its own arm (it may quote the note, or the sentence) is said in the row.

Fisher's exact test, two-sided, on six against six: 6 to 0 p = 0.002, 6 to 1 0.015, 6 to 2 0.061, 6 to 3 0.182. So a gap
of five sessions in six is told apart and nothing smaller is. One arm alone: 6 of 6 leaves the share anywhere from 54% to
100% (exact 95% interval), 3 of 6 from 12% to 88%.

A session counts only where `subtype` is `success`, `is_error` false and `terminal_reason` `completed`, its transcript
reads clean, and its `context` answer names no rule, memory or document beyond its folder's files.

## The runner

`runner/` is panel 274's (`docs/panel/274-briefs/blind/runner/`), its diff in `runner/diff-from-274.txt`. What changed:

- the arms, the order and the inputs are this run's; `CEILING` is 20.00, the author's whole bound, and the runner stops
  before a session where spent + 0.80 + 0.25 would pass it;
- no path of this machine and no person's name is written in a file here: `tools/area.py` works the folders out from
  where git keeps the repository, `tools/names.py` reads the person's names from git as it runs, and `run.log` and the
  copies under `270-reports/blind-runs/` pass through `tools/plain.py`;
- a paid run asks for `predictions.md`'s heading as well as the spec-warden's, and logs the sha256 of both;
- `--first <n>` stops after the first n sessions, so a broken task is seen before the rest is paid for;
- `run.log` names a session's label and never its arm.

## What was run before the first paid session, 2026-12-23

The keys, then `predictions.md` at 02:51:20, then the area, then the free preflight at 02:51:29 (cost 0, clean), then the
commit that carries all four, then the first paid session at 02:52:09. The area had been made once before the
predictions, to try the maker and the check; it was removed whole and made again after them, no session having run.
`fixture/task2-key/run.sh` is the script that ran with its paths made arguments, and is unrun in that form. The sitting's
first key was read end to end on the way: a compiler built from the seed, 0.7.0's, with `ca-certificates` alone stops at
`no_curl`, and with `curl` alone at curl's own exit 77 for want of a store.
