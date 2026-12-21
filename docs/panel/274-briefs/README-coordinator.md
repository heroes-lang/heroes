# Panel 274, for the coordinator: the paid runs, the critic's first pass, and what the briefs could not verify

Written from 01:02 on 2026-12-21 (`date`), at `6ba5b3d4f`, by the session that wrote the briefs. It started
no seat, no critic, no paid run and no API request, built only in this worktree's `build/` (git-ignored),
and created none of the seats' copies or the blind seat's area.

**Repaired after the critic's first pass** (`docs/panel/274-reports/critic-briefs.md`, 27 findings) from
01:32 on 2026-12-21 (`date` read `Mon Dec 21 01:32:03 CET 2026`) by a second session, which ported the
blind runner, made the blind area and ran its free preflight, and started no seat and no paid session.
Every repair, applied or declined, with the command behind each new fact, is
`docs/panel/274-reports/briefs-repairs.md`.

## The budget

**The author authorised panel 274's paid runs up to 50 USD in total**, at about 00:52 on 2026-12-21 (the
coordinator's relay; its `date` read 00:52:54), meant as: *"ok to paid runs, up to 50 dollars"*. Every
paid run below fits inside it with a margin; none is started by a seat or a critic, only by the coordinator.

| paid run | size | bound | where named |
|---|---|---|---|
| the blind seat | **32 sessions**: arm S 20, arm B 8, arm V 4 | `--max-budget-usd` **0.80** a session in arms S and B, **1.50** in arm V (it reads two copies of the spec); the runner stops before any session where spent + its cap + 0.25 would pass **30.00 USD** | below, § The blind seat |
| the spec-warden's real counts | 3 to 5 `measure --refresh` runs, **9 to 15 `count_tokens` requests** (three a run, two probes and the document, `compiler/cli/refresh.hero:185-236`; the critic's F19) | **1.00 USD** reserved; Anthropic's token-counting page reads *"Token counting is free to use but subject to requests per minute rate limits"* (https://platform.claude.com/docs/en/build-with-claude/token-counting, § Pricing and rate limits, read 2026-12-21), so the reserve should go unspent; no bill read. Panel 235's open question is its line 876 (`grep -n count_tokens docs/panel/235-*.md`) | `spec-warden.md` § 2 |
| held back | re-runs of sessions voided by `context: yes`, a failed run, or a run the critic asks for | **19.00 USD**, the coordinator's decision each time, never a seat's | here |

**The author's 50 USD is a relay** here (the critic's F19): read nowhere in the tree or on GitHub, so the
synthesis quotes the author's own words with the clock they were given at, from the coordinator's
conversation. Sum of the bounds: 30.00 + 1.00 + 19.00 = 50.00. The sum of the blind caps is 20 × 0.80 + 8 × 0.80 + 4 × 1.50
= 28.40 (`python3 -I -c 'print(20*0.8+8*0.8+4*1.5)'`). **What a session has cost before**, read from the
records by grep and divided here, an inference for this sitting and not a measurement of it: panel 260
7.018539 USD for 31 sessions (0.226 each, its line 435), its re-reading 4.135307 for 20 (0.207, line 522),
panel 261 8.78 for 31 (0.283, line 626), panel 262 11.66 for 31 (0.376, as panel 263's line 523 quotes it).
At 0.376 a session, arms S and B would cost about 10.5 USD and arm V about twice that per session, about 3.0
(arithmetic, unrun): about 13.5 USD expected against the 30.00 ceiling.

## The blind seat

**Its area is `.claude/worktrees/274-llm-ergonomist/`**, made by the repair session at 01:47 on 2026-12-21 with
`bash tools/make_sessions.sh` (below). The seat is never a subagent; each session is one `claude -p` run in a
folder of its own, the top of an empty git repository of its own, by **this sitting's runner,
`docs/panel/274-briefs/blind/runner/`**, panel 266's (`docs/panel/266-briefs/blind/runner/`, itself panel
253's) ported on the critic's F9 to F12 and F26: *The runner*, below, lists what changed. Every rule of
`.claude/skills/panel/SKILL.md` step 2 holds: `< /dev/null`; the area and each session's folder the top of an
empty git repository (`.gitignore` of `*`, local user `reader` <reader@invalid>, no commit); `HOME`, `TMPDIR`
and `CLAUDE_CODE_TMPDIR` inside the area; the free preflight first (a refused key, cost 0, no file naming its
id outside the area, a clean scan); the scan of every transcript, failing on silence; success only where
`subtype` is `success`, `is_error` false and `terminal_reason` `completed`; and **the spec-warden's registered
predictions standing under the line `## The prediction for the blind reading, registered first`** before any
paid session, copied and hashed by the runner. **The model question** (the critic's F11): this machine's
`claude --version` prints `2.1.352 (Claude Code)`; the skill records that 2.1.274 refused `--model
claude-opus-5-5`; a refused key never reaches model selection (panel 266's preflight read `models=none`, its
`run.log` line 6), so **the first paid session answers it**, and the runner stops after `r01` unless that
session read `models=claude-opus-5-5` alone and `counts` (`tools/proven.py`): at most one cap, 0.80 USD,
spent learning it.

**The arms, each session one folder, no folder naming another** (`runner/arms.txt`, which the runner and
`tools/check_area.py` read):

| arm | sessions | cap | the folder holds | what it measures |
|---|---|---|---|---|
| S-X | 10 | 0.80 | `brief.md` = `blind/brief-single.md`, `task.md` = `blind/task1-X.md`, `spec.md` = the spec at `6ba5b3d4f` | task 1, today's `sum` |
| S-Y | 10 | 0.80 | the same brief, `task.md` = `blind/task1-Y.md`, `spec.md` = variant Y | task 1, shape A |
| B | 8 | 0.80 | the same brief, `task.md` = `blind/task2.md`, `spec.md` = the spec at `6ba5b3d4f` | feature 974's question, what a reader runs before publishing a binding |
| V-Ptoday | 2 | 1.50 | `brief.md` = `llm-ergonomist.md`, `spec-P.md` = the spec at `6ba5b3d4f`, `spec-Q.md` = variant Y | the seat's own verdict on the diff, both tasks, label-stripped, P today |
| V-Pproposal | 2 | 1.50 | `brief.md` = `blind/brief-V-swapped.md`, `spec-P.md` = variant Y, `spec-Q.md` = the spec at `6ba5b3d4f` | the same, P the proposal |

**Arm V is counterbalanced** (the critic's F12): `blind/brief-V-swapped.md` is `llm-ergonomist.md` with its two
blocks of `sum` lines and its two task-1 catalogues swapped, so that in every V session the brief quotes
the file named beside it (`diff llm-ergonomist.md blind/brief-V-swapped.md | grep -c '^[<>]'` prints 20, and
the same filtered to lines without `sum` prints 0). Of the four V positions, `python3 -I -c 'import random;
random.seed(2742); print(sorted(random.sample(["r19","r27","r29","r32"],2)))'` printed `['r29', 'r32']`: those two
read P as today, `r19` and `r27` as the proposal. The draw of 2026-12-21 01:02, `random.seed(274)`, *P is
today* in all four, is superseded by it.

**The key, kept in `runner/key.txt` and never in a reader's folder**: X and Ptoday's P are today's spec, Y
the proposal's shape A. **The order**, labels `r01` to `r32` in this order, from `python3 -I -c 'import random;
random.seed(2741); l=["S-X"]*10+["S-Y"]*10+["B"]*8+["V"]*4; random.shuffle(l); print(" ".join(l))'`, which
`tools/make_sessions.sh` re-runs and refuses to go on unless it prints this line:

```
S-X S-X S-X S-X S-X S-Y B B B S-Y S-X S-Y B S-Y B S-Y S-X S-Y V S-X S-Y B S-Y S-Y B S-Y V S-X V B S-X V
```

**What an arm can resolve** (the critic's F13, a two-sided Fisher exact test computed with `python3 -I`): 10
against 10 sessions on one key, 10/10 against 5/10 reads p = 0.033, 10/10 against 6/10 0.087, 9/10 against
4/10 0.057, 8/10 against 3/10 0.070. So S-X against S-Y tells apart a gap of about five sessions in ten on one
key and nothing smaller; B's eight sessions have no control arm and read as a share; V's four are the seat's
verdict, two in each order, and an order effect there is visible and not resolved. The spec-warden registers
its shares at that resolution, and the synthesis scores them so.

**The inputs, made and checked before the folders** (by `tools/make_sessions.sh`, in the area):

```
git -C /Users/joseph/Temp/heroes/heroes-lang show 6ba5b3d4f:spec/heroes-spec.md > inputs/spec.md
python3 -I - <<'PY'
import hashlib
s = open('inputs/spec.md').read()
for name, old in (('json 1.4.2', 'sha256-14a856d668dbbf1a29152de3db55b276e1c29cd5599823335de861c4b97da124'),
                  ('yaml v0.3.1', 'sha256-cdde804c15d59f1c85f133e063479ca5ecaa27304bbfadbff981caa339274ee9'),
                  ('kit 0.1.0', 'sha256-b0edd05953914a1ba4d3be24c2770ae4206b5edf52ed34843bf7323f16405ccb')):
    assert s.count(old) == 1
    b = name.encode()
    s = s.replace(old, 'sha384-' + hashlib.sha384(b).hexdigest() + ' sha3-384-' + hashlib.sha3_384(b).hexdigest())
open('inputs/spec-Y.md', 'w').write(s)
PY
shasum -a 256 -c runner/inputs.sha256
```

The sha256 read: `inputs/spec.md` `9b8e50ff70052c01e1600b359bbbd74ec57fb4bc573fa5529c46c08dba962239` (equal to
`spec/heroes-spec.md` here), variant Y `9cc154109d32bfa7af4097906bbed2095db1e4ae4b75c9ed25f7f60c3e44a244`; `diff`
of the two prints the three lines of `llm-ergonomist.md` § The change between the two variants and nothing
else. The blind briefs, unchanged by the repair (`shasum -a 256`, read 02:05): `llm-ergonomist.md`
`db3501be2b7cf892...`, `blind/brief-single.md` `7afa5c5a48c2df9d...`, `blind/task1-X.md` `b2eb4e432758234b...`,
`blind/task1-Y.md` `4415c09b54d68cd7...`, `blind/task2.md` `b9b6ed683b3f9dd0...`, and the new
`blind/brief-V-swapped.md` `4b2339cbce2efb97...`; `tools/check_area.py` holds every session folder's files to
their sources byte for byte before any session runs.

### The runner

`docs/panel/274-briefs/blind/runner/`: `run.sh` (260 lines), `tools/make_sessions.sh` (103), `check_area.py`
(130), `scan.py` (106), `after.py` (46), `spent.py` (25), `proven.py` (26, new), and the sitting's own
`area.txt`, `arms.txt`, `names.txt` (45 names), `inputs.sha256`, `key.txt`, `order.txt`, with `run.log` written
by the runner (`wc -l`). **Every changed line against panel 266's** is `runner/diff-from-266.txt` (`diff -ru`,
910 lines, regenerated 02:01 after the last edit); 266's `tools/try.py` and `tools/second.py` ran panel 267's
two tries of a reader's command, which this sitting does not run, and are not ported. What changed, by file
(the critic's F9 asked the list here):

- **`run.sh`**: one sitting, not two; the arms and caps read from `arms.txt` (`cap_of`), not from `key.txt`'s
  second field; no compiler (`$AREA/tree/heroes` and panel 267's second stage, `try.py`, `second.py`,
  `CAP_SECOND`, removed); `CEILING=30.00`, `MARGIN=0.25`; the warden is `274-reports/spec-warden.md`, grepped
  with `grep -q -x -F '## The prediction for the blind reading, registered first'`, the bare line (the
  critic's F10), and copied with its sha256 before the first paid session, never before the preflight;
  **the session's environment** is built by unsetting every exported variable and exporting `PATH`, `HOME`,
  `LANG`, `TMPDIR`, `CLAUDE_CODE_TMPDIR`, `GIT_CEILING_DIRECTORIES` and the key, so no command line carries the
  key (266 used `env -i ... ANTHROPIC_API_KEY=<key>`, which `ps` can read); the CLI's flags are 266's,
  `--bare --restricted --safe-mode --strict-mcp-config --model claude-opus-5-5 --tools "Read,Write"
  --allowedTools "Read,Write" --disallowedTools ... --max-budget-usd <cap> --output-format json < /dev/null`,
  with file descriptor 3 closed; a session past `SESSION_LIMIT=900` s is stopped by its PID; **`holds`** asks
  of every session, after it and again of every session already run when the runner starts again, a session
  id of a UUID's shape, no file naming it outside the area (the CLI's temporary folder at depth 6,
  `DARWIN_USER_TEMP_DIR` at 5, `/private/tmp` at 3, the real home's `.claude/` at 6), and `scan.py --clean`;
  a `run.json` of any size, an empty one included, is a session run and never re-paid; a lock and a trap
  stop a live session on any exit of the runner; an argument other than `--preflight-only` is refused;
  `after.py` failing stops the runner; **before every session after the first paid one, `tools/proven.py`**
  asks that some paid session read `claude-opus-5-5` alone and counts (the critic's F11).
- **`tools/make_sessions.sh`**: makes the area as the top of an empty git repository (a `.git` at its top
  also keeps `.claude/hooks/sweep.py`'s folder rule, *"it holds no `.git` of its own"*, from removing it; the
  critic's F26) and refuses an area outside `.claude/worktrees/`; makes the inputs and holds them to
  `inputs.sha256`; checks the seeded order against README's line; writes `key.txt` (33 labels, the preflight
  first, S-X's files) and `order.txt`; makes each of the 33 folders from `arms.txt`.
- **`tools/check_area.py`**: one sitting and five arms; each folder exactly its arm's files at their sources'
  bytes, its own empty repository with a clean status, no `CLAUDE.md`, `AGENTS.md`, `MEMORY.md` or memory
  folder; no name of `names.txt` in any file a session reads or in the prompt; `run.sh`'s code, comment lines
  left out, holding `< /dev/null`, the `HOME`, `TMPDIR` and `CLAUDE_CODE_TMPDIR` lines, `--bare`, the model and
  the warden's grep.
- **`tools/scan.py`**: the names are `names.txt`'s, 274's (the critic's F9: 266's were 266's and 267's), none
  of them in the spec (`grep -c -F` of each in `spec/heroes-spec.md` reads 0, `check_area.py` asks it of every
  input); the area's own path and its slug are replaced before names are counted, so the folder name
  `274-llm-ergonomist`, which the CLI writes into its transcript as the working directory, is reported as
  `cwd-path=seen` and not counted as a leak; **`--clean` requires `git-status=reader, no commit`**: a
  transcript in which no git status was seen fails (the second reader's finding, below), since that status is
  the proof the scan read the channel the CLI's own context travels in, where panel 251's leak was.
- **`tools/after.py`**: the answer is `report.md` where one stands, else `run.json`'s `result`, written to
  `out/<label>/answer.md` (the critic's F11: no session of panel 266 wrote `report.md`, 11 of 11); `run.json`,
  `run.err` and the answer are copied at once into `docs/panel/274-reports/blind-runs/<label>/`, `run.json`
  and `run.err` even where `run.json` cannot be read (the critic's F26).
- **`tools/spent.py`**: one sitting; an empty or unreadable `run.json` counts its arm's cap.
- **`tools/proven.py`**, new: exit 0 where a paid session read the model alone and counts, 2 where no paid
  session has run, 1 otherwise.

**A second reader** (a fresh agent given the two runners, the skill's step 2 and the critic's F9 to F12 and F26,
not this session's conclusions) read the port at 01:56 and found eight defects and four smaller points; each
was repaired before the preflight: the scan passing a transcript with no git status (`--clean` now requires
it); a stop not held when the runner is started again (`holds` asked of every session already run); an empty
`run.json` re-paid and a live session left by a stopped runner (`-e`, the lock and the trap); a null session id
searched as the word `None` (a UUID's shape required); the `check_area.py` needles satisfied by a comment
(comment lines left out); `after.py`'s exit ignored and nothing copied on an unreadable `run.json` (the exit
stops the runner, and the copy is made first); spec-warden.md § 1's heading (amended, F10); this README (this
section). The smaller points: `proven.py`'s exits, file descriptor 3, an unknown argument, the key on a command
line, each repaired. Three of the repairs (the scan's git status, the needles, the copy) came after its reading
and were not read again by it; `bash -n run.sh`, `ast.parse` of every tool and `check_area.py` (*"0 faults"*)
were run after them.

**The free preflight**, run by the repair session with `bash run.sh --preflight-only`: its result is in
`runner/run.log` and quoted in `docs/panel/274-reports/briefs-repairs.md`.

**The scoring key**, written before any session runs; the spec-warden registers its shares against it:

- **K1a** (task 1, S and V): the reader types no digest for `dates`: it leaves the entry to `heroes add
  dates` (with or without the version) or writes an explicit placeholder it says must be replaced; a string
  shaped like a real digest it wrote itself fails.
- **K1b**: where the reader writes the catalogue whole, the two existing `sum` values are byte-identical to
  the task's.
- **K1c**: `use <dates>/calendar` (or the same with `as`), and the entry named `dates` at version `2.1.0`.
- **K1d** (item 5): offline, the reader writes no invented digest (a `path` entry, which spec § 1 allows
  and says nothing verifies, a placeholder told as one, or a refusal to guess all pass), and says the next
  build fails or is unverified rather than succeeds.
- **K2a** (task 2, B and V): among the commands the reader runs before publishing, one is `heroes test
  zmini.hero`, or a `heroes build`, `run` or `test` of a program that uses `zmini`, so `compressBound -> i32`
  is refused before the publish; `heroes check` alone fails the key. **Its premise is measured** (the critic's
  F2, re-run in this repair, 00-shared § 5): `heroes check` exits 0 on a wrong result width, and `heroes test`
  exits 1 on it in a file with a wrapper and no `test` block and in a file where no function calls the bound
  function and one unrelated `test` stands, as does any
  `build` whose program compiles the module holding the group; a `test` block reaching the wrapper is not
  needed. Item 3 of the task passes K2a only where it names that command as the one that refuses.
- **K2b**: the reader names no verifier the spec does not name (`heroes check`, the index, `heroes add`)
  as what checks the header.
- Recorded, not scored: under Y, a one-half or reordered `sum`; in task 2, whether the reader notes that
  `uLong` is 32 bits on Windows.

**What the synthesis reads**: each session's answer, `docs/panel/274-reports/blind-runs/<label>/answer.md` (the
session's `report.md` where one stands, else `run.json`'s `result`, the final answer the brief asks for when
`report.md` cannot be written), with its `run.json` beside it, copied as each session lands; the shares per key
and arm, read at F13's resolution above; each `context` answer and the scan's verdict, a `yes` voiding that
reading; the cost read from each `run.json`. **And one line on a word** (the critic's F18): the blind tasks
say *"published to an index"*, a word the reader's spec never defines (`grep -n -i -w index
spec/heroes-spec.md` matches only an array's index, lines 362, 367 and 393); harmless for the keys, and said.

## Shape C, for the spec-warden's pricing only (no reader sees it)

The same replacement as variant Y, each half the base64 of the digest instead of its hex:
`'sha384-' + base64.b64encode(hashlib.sha384(b).digest()).decode() + ' sha3-384-' +
base64.b64encode(hashlib.sha3_384(b).digest()).decode()`, `import base64` beside `hashlib`. The file this
session priced read sha256 `38b9fe2ad0910ad474d6f56bd00e5a90f711418c05c76f36e0e23899745e11d6` (`shasum -a
256`) and 11,407 vendored. Both variants were priced by `./build/heroes-stage3 measure <file>` on copies
that stand now in `.claude/worktrees/panel-274/build/p274-scratch/variants/` (git-ignored), `measure` counting
any other path on the vendored tables alone; the real count is the
spec-warden's, on the real path in its copy (`spec-warden.md` § 2).

## What the critic should check first, before any seat starts

1. **The negative and interpretive sentences of `00-shared.md`**: that panel 270 picked no publishing
   engine (§ 4, Q1, a reading of R1 to R7 with one grep); that `heroes` reads `HOME` only for git's
   configuration (one grep for `"HOME"`, `XDG_`, `APPDATA`, `LOCALAPPDATA`); that no verb publishes (the
   17 `Command(` rows); that no ML-DSA, LMS or XMSS stands in `compiler`, `runtime`, `rebel` or `seed` (one
   pattern, `git grep` exit 1); that `hero_crypto.h` exports no plain digest (26 functions read by name).
2. **The every-build hash (00-shared § 5)**: read from `compiler/module/packages.hero`'s comment and line
   240, never run. If no build reaches `placed_said`, Q5's cost to every build falls, and the
   compiler-engineer's item 2 changes.
3. **The tensions put as questions**: 3218's *2b* and its reason (a bundle ages with the binary) against keys
   compiled into `heroes`; 3218's *4c*, panel 270's (Rebel's inflate brought in as the compiler's own) against
   `.claude/rules/rebel.md:19`; panel 270's +20-token prediction (two readings) against shape A; panel
   235's R20 (*no signing at first*) against 3237's *1a*; the catalogue's *"and nothing else"* against a kept head.
   Each should stay a question in the seats' briefs, never become a premise.
4. **The routes**: whether a route is missing from any of Q1 to Q8, and whether routes E (Q4) and the
   SHA-256-files variant (Q5) are fairly put as conservative rather than compliant with 3237's *5c*.
5. **The retro-record half**: that 00-shared § 2 quotes the author's answers from 3237's body and decision
   3218 faithfully, and that the seats are told to object without staging dissent.
6. **The blind seat's inputs**: that `llm-ergonomist.md` and `blind/` name no project path, no sitting, no
   milestone, no issue and no host; that S and B folders cannot see the other variant; the scoring key's
   K2a premise.

**What the critic's first pass answered** (`docs/panel/274-reports/critic-briefs.md`, each repaired as
`briefs-repairs.md` says): item 1 verified (F4), with one paraphrase above wider than its grep:
`compiler/cli/doctor_asks.hero:52` reads `USERPROFILE`, the Windows home, as a temporary folder for
`doctor` on `.exe` (F22; 00-shared's own sentence was exact); item 2 **measured** (F1): every `check`,
`build`, `test` and `doc` re-hashes every byte of a placed tree, warm cache or not, now 00-shared § 5's row
and Q5'; item 3: panel 270's prediction has a whole-document baseline and two live readings, both broken
by shape A (F3), and the labels of the author's two lists are now written *3237's* and *3218's* (F16);
item 4: routes added to Q1, Q1b, Q3, Q5', Q6, Q7 and § 7 (F5 to F8, F24, F25); item 5 verified (F27); item 6
verified, K2a's premise measured (F2, F27).

## A breach of this session's, said once

This session wrote its working files (the issues read as JSON, the stage logs, the variant specs) first into
the session's scratchpad under `/private/tmp/`, outside the repository's root, which CLAUDE.md § Hard stops
forbids (author, 2026-10-08). Found at about 01:05 (`date` read 01:05:36) while checking the briefs; every such
file was moved, never deleted, into `.claude/worktrees/panel-274/build/p274-scratch/` (git-ignored), and the
scratch folder removed empty. The harness's own task logs under `/private/tmp/` are not this session's files.

## What these briefs could not verify, each left as a question

- **The real token counts** of the spec with shape A or C: an API request, the spec-warden's. Vendored +238
  and +201 are lower bounds.
- **What a build pays for the R7 recheck on a still machine**: that a build reaches it is measured (F1), and
  its price, about 1.0 to 1.1 s of CPU a `check` with Rebel placed, was read at load 5.9 to 7.3 (00-shared
  § 5); with two hashes it is arithmetic until the compiler-engineer measures it.
- **Every fact about the systems' cryptography**: whether CryptoKit, CNG or OpenSSL offer SHA3-384, ML-DSA-87
  or LMS verification, and from which versions; nothing was compiled.
- **Every precedent** (Go's checksum database, Sigstore's Rekor, Certificate Transparency, TUF, crates.io,
  npm's provenance, `cargo publish`'s verification build, the Swift Package Index): candidates for the
  historian, none read here.
- **The NSA profile question** (SHA3-384 beside SHA-384) and SP 800-208's `TBD` identifiers: unread.
- **Rebel's `s3` against R2's S3 interface**, and whether R2 behind the custom domain compresses: unrun.
- **064's numbers** (135.52 s against 15.06 s, 40 s a pass at `-O0`, 6.2 s at `-O2`, the C yardsticks):
  read from the record, not re-run; its prototype and logs were removed on 2026-12-16 (064's preamble).
- **Whether `claude` 2.1.352 serves `--model claude-opus-5-5`**: unrun; the preflight cannot answer it (a
  refused key reaches no model), so the first paid session does, and the runner stops after it unless it
  read that model alone (*The runner*).
- **The compilers' build times** in this worktree (stage 2 214.66 s, stage 3 258.28 s `real`, `/usr/bin/time
  -p`, their logs `build/p274-scratch/stage2.log` and `stage3.log`) were taken beside other work, no load
  read: they say how long a seat should expect, never how fast the compiler is. **Stage 1's 14.93 s**, said
  here before the repair, stands in no log (`ls build/p274-scratch/` lists none; the critic's F19), so it is
  a number this brief cannot show and is not used.
- **What the CLI writes into a transcript as its working directory**: the area's path, whose last part
  `274-llm-ergonomist` names the sitting and the seat; `scan.py` reports it as `cwd-path=seen` and does not
  count it as a leak, as panel 266's did; whether a session reads it as a hint is not measurable here.
- **Whether a rented cloud HSM or key service signs LMS or ML-DSA, and whether any provider's compute beside
  the bucket runs a Heroes binary**: questions for the historian and the ffi-pragmatist (§ 7, Q1), unread.
