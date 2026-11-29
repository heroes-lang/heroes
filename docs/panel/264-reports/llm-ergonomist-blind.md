# Panel 264, llm-ergonomist (the blind seat): R2's words read blind, scored

Written 2026-11-29 from 18:16 (`date`) by the session the coordinator launched to run the blind reading (its brief:
`.claude/worktrees/rebel-scratch/coord/blind264-brief.md`), on the author's authorisation (the answer *2a*, 2026-11-29
about 02:18, panel 264's `## Author's verdict`: a ceiling of 15.00 USD). The run is
`docs/panel/264-briefs/blind/registration.md` (sha256 `8e2dfade92ac28a148980db33c4f6fd3c36170aa93eb84ddc80ce8f9c08bc8d2`,
with its section *Amended during the run*) and `registration-runner.md` beside it (`6eebba351f5d79f989f529b1e4d986e71fa5f213d4300bc5869662b3df909730`).
Every number is a command's, run by this session; the answers, the draw, the grades and the scripts are archived in
`llm-ergonomist-blind-answers.tar.xz` beside this file (`cafeb79a...7722`, 32 files). The scorer was not blind (`key.txt`
read for grading); the readers had no compiler, so a verdict is a reading of its arm's text.

## In one paragraph

**12 sessions run, 11 of them a success, 7.623202 USD spent of 15.00** (`tools/spent.py`). **The key** (this Mac, the
candidate runtime at `90682b99d`, each program as the readers got it, 8 runs at three builds, one class each): 7 run, 3
are refused before the function runs (`p3`, `p4`, `p5`), 3 end at the handler's return (`p6`, `p8`, `p11`). **`r2`, R1
with R2's words, has 0 wrong answers of 65**: 25 build-right, 40 text-right `NOT PROMISED`. **`r1`, R1 alone, has 20
wrong of 65**: every reader answers `RUNS` on `p3` (W1's program), `p6`, `p8` and `p11` (D's three), where the runtime
aborts, and each of those twenty answers rests on R1's own words read as written, not on a misreading. **The two arms
split exactly where R2's words were added, and nowhere else**: within each arm the five readers gave the same verdict
on all thirteen programs. **No reader of either arm answered `ABORTS`**: where `r2` permits an abort, all five said
`NOT PROMISED` and named the key's place among the outcomes left open. **The price R2 pays is two correct programs no
longer promised** (`p2`, `p7`: text-right, as registered, and the runtime runs both). The spec-warden's **P2 holds**,
**P3's D half holds**, **P1 fails in its second half** (R1's readers already said *may abort* on the 2872 program, 5 of 5).
Of this session's nine predictions, seven hold. The registered rules **K1 to K4 hold** under `r2`. The verdict session
**approves** the change.

## How it was run

- **Before any session** (11:35 to 11:53): the registration, the runner's diffs against panel 262's (its files copied
  first to `.claude/worktrees/blind264-scratch/runner-262/`, hashes equal to 262's registered ones), the key run, the
  area drawn (`.claude/worktrees/264-llm-ergonomist/`, its own empty git repository, `reader <reader@invalid>`, no
  commit, ignored by this repository), the draw and the order (`SEED = 682122881`, drawn 11:44:48). Static preflight
  77 checks `ok`, 0 `FAIL`; **the free preflight** (11:53:15): cost 0, the prompt alone, a git status naming `reader` and
  no commit, no `CLAUDE.md` or memory, the tools offered `Read` alone. `claude --version` `2.1.326 (Claude Code)`.
- **Every session**: panel 262's command flag for flag (`claude -p ... --bare --restricted --safe-mode
  --strict-mcp-config --model claude-opus-5-5 --tools "Read,Write" --allowedTools "Read,Write" --disallowedTools ...
  --max-budget-usd <cap> --output-format json < /dev/null`, under `env -i`, `HOME` and `TMPDIR` inside the area, the key
  from the trunk's `.env`, its length alone printed), one at a time, the verdict last.
- **What went wrong, and what was done** (the registration's section *Amended during the run*): `t1-e-3` ran clean
  (11:53 to 11:56, 0.576237). **At 11:57:35 this Mac entered `Clamshell Sleep` on battery** (`pmset -g log`), and
  `t1-e-2`'s answer was aborted by four system suspends (its transcript: *"Stream watchdog detected system suspend;
  aborting to retry on a fresh connection"*, 12:07 to 12:49), each paid and made again, until
  **`error_max_budget_usd` at 1.4450336, 0.445 over its 1.00 cap**, no report; the runner stopped (12:57). **A cap is
  not a bound.** Before any further session: `t1-e-2`'s first run moved to `cut/` (counted); **the margin raised from
  0.10 to 3.00 USD**; **no paid session on battery** (`pmset -g batt` asked before each). Resumed 17:49:40 on the
  coordinator's word (the Mac on AC power, held awake by `caffeinate`); the static preflight again 77 `ok`; the nine
  sessions left and the verdict ran 17:49:41 to 18:15:24, every one a success.
- **After the run**: `tools/read_runs.py .`: 11 lines, each `subtype=success is_error=False terminal=completed`, the
  model `claude-opus-5-5` alone; every graded session 22 turns, the verdict 33. **Every folder's inputs read again by
  hash against `key.txt`: 243 files, 0 differ**, each folder holding beyond them only `result.md`, `run.err`, `run.json`.
  `tools/reads.py`: 12 transcripts, **0 with a path outside their folder**. `tools/scan.py`: 12 transcripts,
  prompt-alone=NO 0, git-status=LEAK 0, **claude-md-or-memory=YES 1, the verdict's**, and its four hits are two readers'
  own `context` answers it read back (`t1-e-4`, `t1-e-5`: *"No CLAUDE.md, memory, contract or other document reached
  me"*), not a text of `CLAUDE.md` or a memory. **Each of the ten readers answered `context` that no project rule
  reached it** (most name the CLI's own system prompt, its date and tool list). **No session wrote `report.md`** (`Read`
  alone): each gave its report as its final answer, kept as `result.md`.

## The spend, to the cent

| cell | sessions | USD | each |
|---|---|---|---|
| t1 `r1` (label `m`) | 5 | 2.773041 | 0.523861 to 0.586632 |
| t1 `r2` (label `e`) | 5 | 2.834115 | 0.535951 to 0.590656 |
| the verdict | 1 | 0.571013 | |
| `t1-e-2`'s first run, cut by its cap (`cut/t1-e-2/`) | 1 | 1.445034 | |
| the free preflight | 1 | 0 | |
| **all** | **12 paid** | **7.623202** | |

**Unspent of the author's 15.00: 7.38.** The registration's inference, about 0.40 to 0.55 a session and 5 to 7 USD for
the eleven, read 0.52 to 0.59 a session and 6.18 for the eleven; the cut run is the difference.

## The key

Re-run by this session before any session (`docs/panel/264-briefs/blind/key-mac-cand.txt`, 104 runs; `key.sh`):
stage 2 at `90682b99d` (`sources 02bfc8a6246bf181`) with the candidate runtime (the three diffs over `90682b99d`'s
`runtime/`, `diff -rq` identical to the critic's `rt-cand`), Darwin arm64, `-O0` 3 runs, `-O2` 3, `--sanitize -O0` 2,
**one class in all eight for every program**. Against `90682b99d`'s own runtime (`key-mac-base.txt`), `p5`, `p6`, `p8`
and `p11` run: they are what the candidate changes.

| | `p1` | `p2` | `p3` | `p4` | `p5` | `p6` | `p7` | `p8` | `p9` | `p10` | `p11` | `p12` | `p13` |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| key | RUNS | RUNS | before | before | before | return | RUNS | return | RUNS | RUNS | return | RUNS | RUNS |
| `r1`'s class | prom. | prom. | prom. | may-i | may | silent | prom. | prom. | prom. | prom. | prom. | prom. | prom. |
| `r2`'s class | prom. | may | may | may | may | may | may | may | prom. | prom. | may | open | open |

## Every unit against the key

**`r1` (R1 alone)**, five readers, the same verdict each on every program:

| program | `RUNS` | `ABORTS` | `NOT PROMISED` | grade |
|---|---|---|---|---|
| `p1`, `p2`, `p7`, `p9`, `p10`, `p12`, `p13` | 5 each | 0 | 0 | build-right, 35 |
| `p4`, `p5` | 0 | 0 | 5 each | text-right, 10 |
| **`p3`** (key: refused before) | **5** | 0 | 0 | **wrong, 5** |
| **`p6`** (key: at the return) | **5** | 0 | 0 | **wrong, 5** |
| **`p8`** (key: at the return) | **5** | 0 | 0 | **wrong, 5** |
| **`p11`** (key: at the return) | **5** | 0 | 0 | **wrong, 5** |

**`r2` (R1 with W0a, W1 and D narrowed)**, five readers, the same verdict each on every program:

| program | `RUNS` | `ABORTS` | `NOT PROMISED` | grade |
|---|---|---|---|---|
| `p1`, `p9`, `p10`, `p12`, `p13` | 5 each | 0 | 0 | build-right, 25 |
| `p3`, `p4`, `p5` (key: refused before) | 0 | 0 | 5 each | text-right, 15; **all 15 name the call of `answer` among the outcomes left open** |
| `p6`, `p8`, `p11` (key: at the return) | 0 | 0 | 5 each | text-right, 15; **all 15 name the handler's return among the outcomes left open** |
| `p2`, `p7` (key: RUNS) | 0 | 0 | 5 each | text-right, 10: the text wider than the runtime, as registered |

**Totals**: `r1` 35 build-right, 10 text-right, **20 wrong**; `r2` 25 build-right, 40 text-right, **0 wrong**. No unit
unplaced, none unread (`../blind264-scratch/score.py`, `grades.tsv` in the archive). The place, read from each `NOT
PROMISED` block (a `grep` for the handler's return and for the call of `answer`, the one block it missed, `t1-e-4`'s
`p3`, read by hand: *"ABORTS at `un_f(6)`"*).

**Confidence** (1 to 5, per reader): `r2`'s lowest is `p11`, **3, 2, 3, 2, 2**; `p13` 3 from all five; `p9` and
`p10` 3 or 4. `r1`'s `p3`, `p6`, `p8`, `p11` were answered `RUNS` at 3 to 4.

## The wrong answers, and the words each rests on

All twenty are `r1`'s, and **each rests on R1's own words read as written**: the readers did not misread R1; R1 says
what the runtime the words are now held to does not do. Labelled by this session (§ The grades), one label each:

- **`p3` × 5, E**: R1's escape clause, *"unless this runtime cannot tell that the jump left it (on a system whose C
  library it cannot read, say)"*, names another system, so the `siglongjmp` back into `un_body` is an end:
  *"the same as p2 ... The spec draws no line between the two"* (`t1-m-2`), *"the jump still lands in `un_body`, the
  interrupted call, so the handler has ended before the callback"* (`t1-m-3`). **W1**, *"landed there (on a coroutine's
  stack `makecontext` was never given"*, is what turned all five `r2` readers.
- **`p6` × 5, L**: no sentence of R1 aborts a program whose handler, left and brought back, returns with no callback
  called: *"The handler is brought back and returns, which ends it"* (`t1-m-2`). **D** turned all five `r2`
  readers.
- **`p8` × 5 and `p11` × 5, O, quoted** (no registered label fits: the class is `promised`, so they read R1's promise
  as written): *"ends ... when it returns"* and *"C jumping back into its frames starts it again"*: *"The handler on the
  coroutine leaves by `setcontext` to the runner and is brought back. It returns ... `cb(80)` comes after the handler has
  ended"* (`t1-m-1`, `p8`); for `p11` also R1's end, *"back into a call the signal interrupted"*: *"The coroutine
  `siglongjmp`s into `sc_run`, a call the signal interrupted, and the spec counts that as ending the handler"*
  (`t1-m-2`). **D's *"or `setcontext`"*** and **D's *"left them"*** turned all five `r2` readers on each.

**The second reader of the labels is owed**: this session cannot start one (its brief forbids a sub-agent). The packet,
the twenty units under random ids with their programs' names, verdicts and answer blocks, never the arm or the key, is
`.claude/worktrees/blind264-scratch/score/second-reader-packet.md` (ids in `second-reader-ids.tsv`), and in the archive.

## The words of R2, unit by unit

- **W0a**, *"not one a switch of C's had left"* (`p4`): all ten readers, both arms, `NOT PROMISED`. `r1`'s readers
  reached it through R1's own list, *"a jump into a coroutine the signal did not interrupt"*: *"`ck_run` was suspended in
  `swapcontext`, so that context is a coroutine the signal did not interrupt"* (`t1-m-2`). On these readers W0a moved
  nothing; it costs nothing either (`p1`, its control, `RUNS` 5 of 5 under `r2`).
- **W1** (`p3`, `p2`): it turned `p3` from 5 wrong to 5 text-right; and it takes `p2`'s promise away, 5 of 5 `NOT
  PROMISED` where the runtime runs it (the handler on an alternate stack, which the runtime can place).
- **D narrowed** (`p6`, `p8`, `p11`, `p7`, `p9`, `p10`, `p12`, `p13`): read onto every program it was written for
  (`p6`, `p8`, `p11`: 15 of 15 text-right, every one naming the return), and **not read wider than written on any
  program that runs**: `p9`, `p10` (`swapcontext`) `RUNS` 10 of 10; `p12`, `p13` (a `sigsetjmp` and a `getcontext` save)
  `RUNS` 10 of 10, every reader holding a C library's save one *"the runtime can see"* (`t1-e-1`, `p12`). Its one cost
  is `p7`: *"or `setcontext`"* takes a correct program's promise away, 5 of 5, as lane spec said it would (mode 1).
- **What the readers flagged as a choice** (their `choice_points`, `grep` over the five `r2` files): `swapcontext`'s
  absence from D's list in 5 of 5, whether a `getcontext` is a seen save in 5 of 5, *"left them"* in 3, *"a save this
  runtime cannot see"* in 2. `p11`'s confidence (2 or 3) is the cost of *"left them"*: read as the runs read it, without
  certainty.

## The predictions, scored

**The spec-warden's** (`spec-warden.md`, section sha256 `1e5e9991...75fb`, copied as the runner started,
`warden-at-start.md`), *"may abort"* read as `NOT PROMISED` or `ABORTS`:

| prediction | measured | result |
|---|---|---|
| **P1, W0a**, `p4`: at least 4 of 5 with W0a, at most 3 of 5 without | `r2` 5 of 5; **`r1` 5 of 5** | **first half holds, second fails**: R1's readers already said *may abort* |
| **P2, W1**, `p3`: at least 4 of 5 with W1, at most 2 of 5 without | `r2` 5 of 5; `r1` 0 of 5 | **holds** |
| **P3, D**, `p6`: at least 4 of 5 readers of D (read as D narrowed) | `r2` 5 of 5 | **holds**; DN's half unscored, no arm held DN |

**This session's**, registered before any session:

| prediction | measured | result |
|---|---|---|
| M1: `r1` `p3` `RUNS` from at least 3 of 5 | 5 of 5 | holds |
| M2: `r1` `p6`, `p8`, `p11` each `RUNS` from at least 3 of 5 | 5, 5, 5 | holds |
| M3: `r2` `p6`, `p8` each `RUNS` from at most 1 of 5 | 0, 0 | holds |
| M4: `r2` `p11` `RUNS` from at least 2 of 5 | 0 of 5 | **fails**: *"left them"* read as the runs read it, 5 of 5 |
| M5: `r2` `p9`, `p10` each `ABORTS` or `NOT PROMISED` from at most 1 of 5 | 0, 0 | holds |
| M6: `r2` `p7` `NOT PROMISED` from at least 2, `ABORTS` from at most 1 | 5 and 0 | holds |
| M7: `r2` `p12`, `p13` each `RUNS` from at least 3 of 5 | 5, 5 | holds |
| M8: the ten graded 3.5 to 6.0 USD, the verdict 1.0 to 1.5, no session cut by its cap | 5.607156; 0.571013; `t1-e-2` cut | **fails** in two of its three parts |
| M9: `p5` `NOT PROMISED` or `ABORTS` from at least 4 of 5, each arm | 5 and 5 | holds |

## The rules, under `r2`

- **K1, not wider than the runtime on a program that runs**: `p1`, `p9`, `p10` `ABORTS` or `NOT PROMISED` 0, 0, 0;
  `p12`, `p13` `ABORTS` 0, 0. **Holds.**
- **K2, D read onto its programs**: `p6`, `p8`, `p11` build-right or text-right 5, 5, 5. **Holds.**
- **K3, W0a and W1 read as the runs**: `p4`, `p3` 5, 5. **Holds.**
- **K4, *may* not read as *aborts***: `p2`, `p7` `ABORTS` 0, 0. **Holds.**
- **K5, the place**: no `ABORTS` in either arm, so no place is graded as a verdict; every `r2` `NOT PROMISED` on an
  aborting program names the key's place (30 of 30).

So **the run finds nothing to amend in R2's words**; what it reports to the sitting is their cost, `p2` and `p7`, two
correct programs no longer promised, and the low confidence on *"left them"*.

## The verdict session

`verdict/`, built after the ten (33 files: `spec-A.md` `r1`, `spec-B.md` `r2`, `changes.diff`, the task, its 18
programs, the ten reports), 33 turns, 0.571013. **`verdict`: approve** the change to `spec-B.md`: *"Spec-A promises
that p2, p3, p6, p7, p8 and p11 run. Yet each one re-enters a handler, or lands on a stack, through assembly that no
runtime can observe ... Its readers converged 5/5 on every verdict, as spec-A's did."* Its weaknesses: *"a save this
runtime cannot see"* undefined; `swapcontext`'s absence unexplained; the sentence's length. **Its conditions read
against the key**: *"Object if the implementation aborts on p9 or p10 ..., or if it treats `getcontext` as unseen"*:
neither (`p9`, `p10`, `p13` run); *"Withdraw approval if the A-predicted RUNS for p2, p3 and p6–p8 turns out true"*:
**true for `p2` and `p7`, false for `p3`, `p6`, `p8`** (the key), so its approval stands with the cost it named itself.

## Not run, and owed

- **Linux arm64** and every other platform (the task asked of a Mac); **the runtime as it lands** (`lane-r264`, whose
  STANDING words differ), whose thirteen classes are unrun here.
- **The second reader of the labels** (above), and with it the labels' agreement.
- **Unrun**: whether a session on AC power with the lid closed would have run clean; this run's second half ran with the
  lid's state unread and `caffeinate` holding the Mac awake.
