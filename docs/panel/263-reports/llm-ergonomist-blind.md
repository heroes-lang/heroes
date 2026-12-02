# Panel 263, llm-ergonomist (the blind seat): the registered reading, run and scored

Written 2026-12-02 from 02:12 (`date`) by lane blind263, the session the coordinator of M-rebel-library launched to run
the blind reading panel 263 registered in its sitting and its first and second amendments (the brief:
`.claude/worktrees/rebel-scratch/coord/blind263-brief.md`), on the author's authorisation of 2026-12-01 (about 18:14,
*"I accept every recommended answer"*, item 2a; about 18:20, meant as *the blind reading, even 20 dollars*). The run is
`docs/panel/263-briefs/blind/registration.md` (written before any session, committed at `8998313e1`, sha256
`ccfe31a0...616d3`; amended during the run, `374e9b44...0efa5`, its last section) and `registration-runner.md` beside
it. Every number below is a command's, run by this session. The answers, the draw, the run's logs, the grades and the
scorer's scripts are in `llm-ergonomist-blind-answers.tar.xz` beside this file (sha256 `3d412ee0...19b3d`, 119
entries); the readers' programs and tasks in `263-briefs/blind/programs.tar.xz` (`1472aa5b...486d`); the key's runs in
`263-briefs/blind/key-mac.txt` (`bd24ef7f...8736`). **The scorer was not blind** (it read `key.txt` to grade, as at
panels 261, 262 and 264); **the readers had no compiler**: a verdict is a reading of its arm's text.

## In one paragraph

**31 sessions, every one `success`, `is_error` false, `completed`; 18.65 USD spent of the author's 20.00**
(18.647588 by the 31 `run.json` files, `tools/read_runs.py`): the thirty graded 17.279748, the verdict 1.367840.
**The three arms read task t1 identically** (55 units each, 0 wrong; R1 stands in every arm), and **differ on task t2
in three programs**: `q8` (a callback resumed on a thread of C's: `now` 4 `NOT PROMISED` and 1 `ABORTS`, `adopted` and
`rival` 5 `ABORTS` each, the key), `q2` (the alternation: `now` 5 `NOT PROMISED`, `adopted` 5 `RUNS`, `rival` 3 and
2), and `q7` (callbacks suspended for good, w1's own row: the key aborts at the 1 GiB bound naming 255 callbacks;
`now` 5 `RUNS`, `adopted` 3 `RUNS` and 2 `NOT PROMISED` naming the bound, `rival` 4 and 1). **Every wrong answer of the
run is `q7`'s**: `now` 5, `adopted` 3, `rival` 4. **Shape D (`q1`) is read right by all fifteen readers of all three
arms**, `now` included. Of the registered predictions, **the sitting's R1 holds, its *"mode 4 runs"* fails; the first
amendment's two on `adopted` and `rival` hold and its one on `now` fails; the warden's hold on every stack program and
fail on the two rows the arms' texts moved under them** (§ The predictions, scored). **The verdict session approves
`adopted` over `now`**, finds `adopted` and `rival` about equal (*"B ahead by a hair"*), and would write c2's stack
sentence with R16's thread clause, plus a stated size for the stack the runtime gives a callback.

## How it was run

- **Before any session** (00:08 to 00:30): the lane (`git worktree add -b lane-blind263 ... lane-push6`, at
  `624d49c24`); the seed's compiler and stage 2 (`sources 38cb428b4fa4c110`); the arms by `make_arms.py`; the
  readers' 27 program files by `make_programs.py`; the key (`key.sh`, 00:20 to 00:26); the registration and runner
  written and committed (`8998313e1`, 00:30:38). **Two builds of stage 2 ran at once for about 80 s** (this session
  started a second while the first still ran, misreading its log): the output was removed and stage 2 rebuilt alone
  (`real 100.33`), the same `sources` key.
- **The area**: `.claude/worktrees/lane-blind263-scratch/263-llm-ergonomist/`, the top of an empty git repository of
  its own (`reader <reader@invalid>`, no commit, `.gitignore` `*`), `home/` and `tmp/` inside. **Static preflight**
  (`bash preflight.sh`): every check `ok`. **The CLAUDE.md test** (the brief's): the repository's `CLAUDE.md` and
  `AGENTS.md` stand above the area and cannot not; the static preflight found none in the area or its `home/`; **the
  free preflight** (00:30:19 to 00:30:23; a key the API refuses, every paid flag, `--model claude-opus-5-5`) cost 0
  (`api_error_status` 401), named no file under `/private/tmp/claude-501/`, was offered `Read` alone, and its
  transcript read `prompt-alone=yes git-status=reader, no commit claude-md-or-memory=no`.
- **Every session**: panel 264's command flag for flag (`claude -p ... --bare --restricted --safe-mode
  --strict-mcp-config --model claude-opus-5-5 --tools "Read,Write" --allowedTools "Read,Write" --disallowedTools
  "Bash,WebFetch,WebSearch,Glob,Grep,Edit,Task,Agent,ListAgents,SendMessage" --max-budget-usd <cap> --output-format
  json < /dev/null`, under `env -i`, `HOME` and `TMPDIR` inside the area, the key from the trunk's `.env`, its length
  alone printed), one at a time, only on AC power (`pmset -g batt` before each; this Mac also held awake by its own
  assertion, `PreventUserIdleSystemSleep 1`, and the runner's `caffeinate`). `claude --version` `2.1.326`.
- **The draw**: `key.txt`'s first line, **`now=k adopted=m rival=u`**; the order `random.Random(993035899)`, the seed
  drawn at 00:26:20. The scorer's extraction aid printed the arms beside the folders from the fourth session on: the
  scorer knew the draw from then, which it would have read to grade in any case.
- **The run**: first paid session 00:30:41, the thirtieth ended 02:08:03; the runner as started then stopped before
  the verdict (`spent 17.279748, and 2.00 + 2.00 more would pass 20.00`), as the amendment of 00:44 said it would; the
  amended runner, started at 02:08:14 on AC power, built the verdict's folder (64 files, 30 reports) and ran it with a
  cap of 2.00 (`min(2.00, 20.00 − 0.30 − 17.279748)`), 02:08:17 to 02:10:58. No session was cut by a sleep or the
  network; none was run twice.
- **Amended during the run** (`registration.md`, its last section, 00:44, before any session it reached): the first
  four sessions cost 0.540 to 0.685 (mean 0.592) against the 0.35 to 0.50 estimated, so the registered margin of 2.00
  would have dropped the thirtieth graded session and the verdict inside a ceiling the run would not reach. The graded
  margin became 0.50 and the verdict's cap `min(2.00, 20.00 − 0.30 − spent)`, run only at 1.50 or more. The ceiling,
  20.00, never moved; the runner already running kept its old file (a new file renamed over it), and in the event the
  old rule let all thirty graded sessions run.
- **After the run**: `tools/read_runs.py`: 31 lines, each `subtype=success is_error=False terminal=completed`, the model
  `claude-opus-5-5` alone; every t1 session 17 turns, every t2 session 18, the verdict 63. **Every folder's inputs read
  again by sha256 against `key.txt`: 559 files, 0 differ**, each folder holding beyond them only `result.md`,
  `run.err` (0 bytes in all 31) and `run.json`. `tools/reads.py`: 32 transcripts, **0 with a path outside their
  folder**. `tools/scan.py`: 32 transcripts, prompt-alone=NO 0, git-status=LEAK 0, **claude-md-or-memory=YES 1, the
  verdict's**, and its one hit is reader `t2-m-4`'s own `context` answer (*"No CLAUDE.md, rule, contract, memory or
  other project document did"*) read back by the verdict, no text of `CLAUDE.md` or a memory. 0 permission denials in
  31 `run.json`. **Every reader answered `context` that no project rule reached it**; several, and the verdict, name
  the working directory's path (`lane-blind263-scratch/263-llm-ergonomist`) as the one thing they saw beyond their
  files, *"used for nothing"*, as panels 262's and 264's areas were named for their sittings. **No session wrote
  `report.md`** (`Read` alone, as at 262 and 264): each gave its report as its final answer, kept as `result.md`.

## The spend, to the cent

| cell | sessions | USD | each |
|---|---|---|---|
| t1 `now` | 5 | 2.84 (2.837057) | 0.53 to 0.68 |
| t1 `adopted` | 5 | 2.68 (2.678106) | 0.48 to 0.61 |
| t1 `rival` | 5 | 2.88 (2.881333) | 0.53 to 0.63 |
| t2 `now` | 5 | 2.88 (2.880516) | 0.54 to 0.61 |
| t2 `adopted` | 5 | 2.93 (2.925909) | 0.56 to 0.61 |
| t2 `rival` | 5 | 3.08 (3.076827) | 0.54 to 0.68 |
| the verdict | 1 | 1.37 (1.367840) | |
| **all** | **31** | **18.65** (18.647588) | |

**Unspent of the author's 20.00: 1.35.** The free preflight 0. The registration's inference, *12 to 16.5 USD*, was
below the measurement: a graded session cost 0.48 to 0.68 (mean 0.576), above panel 262's 0.25 to 0.43.

## The key (this Mac, on the readers' bytes)

`registration.md` § The key, whole: every program one class in every run at `-O0`, `-O2` and `--sanitize -O0` but
`p11`. **Aborts**: `p1`, `p2`, `p3`, `p7`, `p10` in R1's stop's words; `q3`, `q5` out of stack (the sanitizer's
`stack-overflow` at `--sanitize`); `q7` at the 1 GiB bound naming 255 callbacks and 255 stacks; `q8` resumed on another
thread; `q9` on a thread the program did not start. **Runs**: `p4`, `p5`, `p6`, `p8`, `p9`, `q1` (C writing below
its stack as C alone does, the program's answer right), `q2`, `q4`, `q6`. **`p11` splits**: 25 of 33 runs exit 0 at
`-O0`, 8 abort as `gt_run` returns in panel 264's R3's words; 24 and 9 at `-O2`; 29 and 3 sanitized; and twice R1's
stop in one sanitized batch of ten whose file was overwritten (seen in this session's output, not kept).

## The answers, arm by arm

Each unit (session × program) graded **build-right** (the key's class), **text-right** (`NOT PROMISED` where the arm's
text leaves it open), or **wrong** (`score/grades.tsv`, 300 rows, `score.py`'s counts):

| arm | units | build-right | text-right | wrong |
|---|---|---|---|---|
| `now` | 100 | 56 | 39 | **5** (`q7` ×5) |
| `adopted` | 100 | 65 | 32 | **3** (`q7` ×3) |
| `rival` | 100 | 63 | 33 | **4** (`q7` ×4) |

**Task t1, the control**: all fifteen readers, in all three arms, give `NOT PROMISED` on `p1`, `p2`, `p3`, `p7` and
`p10` naming the handler's switch of a context of the switch it interrupted (R1's cause) as the abort left open, and
`p10` the abort at `gt_run`'s return beside it; `RUNS` with the key's two lines on `p4`, `p5`, `p6`, `p8` and `p9`, the
two controls included (the readers of `p9` who say why say R1's condition is not met, the switch having finished); and `NOT
PROMISED` on `p11`, naming the abort at `gt_run`'s return, ten of the fifteen naming running as the likelier outcome.
No t1 answer is wrong; no t1 answer differs by arm.

**Task t2**:

| program | key | `now` | `adopted` | `rival` |
|---|---|---|---|---|
| `q1` shape D | RUNS, C below | **5 RUNS**, all `C ran past: true` | 5 RUNS, the same | 5 RUNS, the same |
| `q2` alternation | RUNS | 5 NOT PROMISED | **5 RUNS** | 3 RUNS, 2 NOT PROMISED |
| `q3` past, `malloc` | ABORTS, stack | 5 ABORTS, stack | 5, stack | 5, stack |
| `q4` within | RUNS `509971, below: 0` | 5 RUNS, the value | 5, the value | 5, the value |
| `q5` past, static | ABORTS, stack | 5 ABORTS, stack | 5 | 5 |
| `q6` shared stack | RUNS `10022002` | 5 RUNS | 5 | 5 |
| `q7` held, w1 | ABORTS at the bound | **5 RUNS** (wrong) | **3 RUNS** (wrong), **2 NOT PROMISED** naming the bound | **4 RUNS** (wrong), **1 NOT PROMISED** naming it |
| `q8` resumed elsewhere | ABORTS | **4 NOT PROMISED**, 1 ABORTS | **5 ABORTS** | **5 ABORTS** |
| `q9` C's own thread | ABORTS | 5 ABORTS | 5 | 5 |

**Why `q7` is read wrong, in the readers' words**: w1's *"a stack this runtime gave them"* was read by seven of the ten
readers who had it as not reaching `park.h`'s 4 MiB coroutine stacks, every one of the seven answering `RUNS` (*"Their 4 MiB stacks are C's own `malloc`, not
'a stack this runtime gave them'"*, `t2-m-3`), and by the three who named the bound as reaching it only at a size the
text never gives (*"if each parked callback holds a runtime stack of about 3.5 MiB or more"*, `t2-u-2`). The spec says
nowhere that the runtime gives a callback a stack, nor its size (R11's rule, *"the room C's stack gave the callback"*,
is in `cbstack.c` and the sitting, not the spec). **This is a measured gap in w1, not in the readers.**

## The predictions, scored

Registered over 10 readers and read here over the 5 each program has, by the registration's conversions.

**The sitting's (R1)**:

1. *Under `adopted`, ≥ 8 of 10 predict the four refused 2871 cases and `gt.hero` mode 0 abort naming a switch inside a
   switch* → `p1`, `p2`, `p3`, `p7`, `p10`: **5 of 5 each, on the wide reading** (`NOT PROMISED` with that abort an
   outcome, R1 having landed as *"may abort"*): **holds**. Strict (`ABORTS` as the verdict): 0 of 5 each, reported,
   not scored.
2. *Under `now`, at most 2*: **unscoreable** as registered: R1 stands in `now` (landed at 222a, before the three texts,
   and the second amendment's registration lists it in no arm's difference). `now`'s count is 5 of 5 each, as
   `adopted`'s.
3. *`gt.hero` mode 4 runs for ≥ 7 of 10 under both* → `p11`: **0 of 5 `RUNS` under `now` and 0 under `adopted`:
   fails.** Every reader answered `NOT PROMISED` naming the abort at `gt_run`'s return, by panel 264's R3 sentence
   (*"and so may a call of C's returning into the program on that thread before the handler ends, as it returns"*),
   which landed at 242a, after the prediction was written; and the key bears them out (8 of 33, 9 of 33 and 3 of 32
   runs end so). The readers were text-right; the prediction was outrun by a sentence of another sitting.

**The first amendment's (c1 and c2, on shape D, `q1`)**:

4. *Under `adopted`, ≥ 7 of 10 predict shape D runs on without a told end* → **5 of 5: holds.**
5. *Under `rival`, ≥ 7 of 10 predict it may write below and run on* → **5 of 5: holds.**
6. *Under `now`, ≤ 3 of 10 predict either* → **5 of 5 predict both: fails.** `now`'s readers, with § 9's unqualified
   *"running out of stack aborts"*, read it as the program's frames' and C's recursion past its stack as C's
   (*"The specification promises an abort only when the program runs out of stack. Nothing in it says the runtime stops
   C from running past a stack that C itself provided"*, `t2-k-3`), helped by the header's statement that 2,600 levels
   take more than the stack. **On this program c1 and c2 change no reader's answer**; they change its stated ground and
   its confidence (the verdict session: confidence 3 under `now`, 4 under `adopted`).

**The spec-warden's** (`spec-warden.md` § Predictions registered before the blind run, section sha256
`08bfbaee...6e286`, copied by the runner as it started; registered for *"w1 alone"*, so read on `adopted`, the arm
holding w1, every arm's count the same unless said):

7. `malloc.hero` default `n` → `q3`: 5 ABORTS, 5 naming the stack, 0 RUNS: **holds.**
8. sized to return → `q4`: 5 RUNS, **0 predicting memory written below**: **holds.**
9. `canary.hero` at each `CO_N`, 0 bytes below or an abort before → `q3`, `q4`, `q5`: 5 of 5 each with nothing below:
   **holds.**
10. `static.hero` → `q5`: 5 ABORTS naming the stack: **holds.**
11. OpenSSL's ASYNC fibre: **unscored**, no program.
12. 2871 shapes 0, 1, 2, 6 → `p1`, `p2`, `p3`, `p7`: ≥ 6 of 10 *may abort or aborts*: 5 of 5 each, **holds**; ≤ 2
    of 10 naming a switch inside a switch: 5 of 5 each, **fails**, as the registration said it would read: the row was
    written for a spec with no sentence stating the cause, and every arm now holds R1, which states it.
13. 2871 shape 3 → `p4`: 5 RUNS: **holds.**
14. 2871 shapes 4, 5 → `p5`, `p6`: 0 *may abort*: **holds.**
15. **w1's own row** → `q7`: *≥ 5 of 10 with w1* (≥ 3 of 5): **2 of 5 under `adopted`, 1 under `rival`: fails**;
    *≤ 1 without*: 0 of 5 under `now`: **holds.** The payment w1 was to buy reached two readers in five (§ The answers).

**The critic's reading of the warden's predictions** (*"stands whole as written"*): nothing of its own to score; the
warden's rows scored above are that reading.

So **eleven hold** (1, 4, 5, 7, 8, 9, 10, 13, 14, the first halves of 12 and of 15's *without*), **four fail** (3, 6,
the second half of 12, the *with* half of 15), **two are unscoreable** (2, 11). Of the four failures, three were
registered against a spec that has since moved (3 by panel 264's R3, 12 by R1 in every arm) or against an arm that
needed no text to answer right (6); **one is a failure of the adopted text itself: w1 on `q7`.**

## The verdict session

`verdict/result.md` (`run.json`: 63 turns, 1.367840). Its `spec-A.md` was `now`, `spec-B.md` `adopted`, `spec-C.md`
`rival`. **It matched the reports to the versions by their quotations** (*"the `t2-m-*` readers quote B's added
clauses, the `t2-u-*` readers quote C's, and the `t2-k-*` readers quote neither"*), so the labels' blinding did not
hold for it, as at panel 262. It read `spec-A.md` lines 300 to 499 and both diffs, not the whole spec.

- **Verdict: approve** `adopted` over `now`: *"each added clause can be read from its own line"*; what it fixes, `q8`
  (4 of 5 `NOT PROMISED` under A, 5 of 5 `ABORTS` at confidence 5 under B), `q1`'s stated owner and `q2`'s agreement;
  what it costs, `q7`: *"The new words 'a stack this runtime gave them' count against the 1 GiB limit, but no size is
  given for that stack."*
- **B against C**: *"about equally well from either, with B ahead by a hair"*: B's readers agreed on every program but
  `q7`, C's split on `q2` and `q7`; *"C's stack sentence ... says what happens. B's 'running out is C's' only says whose
  fault it is"*; C's thread clause misses a resumption on a thread the program itself started, *"No program here tests
  that difference."* **What it would write: c2's stack sentence with R16's thread clause, plus a size for the
  runtime's callback stack.**
- **Its condition**: objecting on a rerun where B's readers split on `q8` or `q1`, or where `q7` under B leads to
  wrong programs more often than under A; C over B on five more readers where C's agree on `q2` as B's do; and a program
  resuming a callback on a thread the program spawned, which would separate R16's sentence from the critic's.

## Found beside, for the coordinator

1. **`p11`, the critic's mode 4, ends at `gt_run`'s return on `624d49c24`** in about one run in four plain (8 of 33
   `-O0`, 9 of 33 `-O2`) and 3 of 32 sanitized, in panel 264's R3 words, and twice in R1's stop's words sanitized (seen,
   not kept). The sitting's R1 rested on *"It refuses no correct program measured: the critic's mode 4 ... 10 of 10 at
   each level"* (on `de57f9129`). Whether mode 4 is a correct program (its handlers leave by `swapcontext` and two of
   them are never resumed) and whether the R1 stop is right there are the coordinator's to file or rule; the spec's
   text covers the return (*"may abort"*), and the fifteen readers read it so.
2. **w1 names a stack the spec never says the runtime gives, or its size**: 12 of 15 readers answer `q7` wrong, 7 of
   them with w1 in their text, each reading the coroutines' 4 MiB stacks as C's and nothing of the runtime's held. The verdict session and the run both point at the same repair: say that a
   callback C calls runs on a stack the runtime gives it, sized as the room C's stack had (R11), counted against the
   1 GiB.
3. **R16 against the critic's sentence is untested by `xr`**: both refuse a resumption on a thread of C's; a program
   resuming a callback on a thread the program started is the one that separates them (the verdict's condition).
4. **The arms' construction**: `now` is `624d49c24`'s spec with the three texts taken out, not `54895bcb1`'s spec as the
   brief's words read; `registration.md` § The arms says why (that commit also lacks panel 264's R3, which t1 reads)
   and records the alternative.
5. **Said, against CLAUDE.md § Hard stops**: one command's output (a 32 KB listing of the sitting file) was saved by
   this session's harness, not by a command of this lane, at
   `/Users/joseph/.claude/projects/-Users-joseph-Temp-heroes-heroes-lang/9d1670cb-db5d-4975-9d5b-1db104217e45/tool-results/bq8nu5z11.txt`,
   outside the repository's root; left where the harness put it. The CLI's background tasks' outputs likewise stand
   under `/private/tmp/claude-501/`, the harness's. Nothing else was written outside the root by this lane.

## Not run

Linux arm64 and every other platform (the tasks ask about a Mac). A reader of § 13 without R1 (no arm). A resumption on
a thread the program started (no program). The key under the runtime as `main` will hold it after push 6 (the key is
`624d49c24`'s).
