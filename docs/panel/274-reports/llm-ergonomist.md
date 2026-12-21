# Panel 274, the llm-ergonomist seat: the blind reading, scored

Started at 02:54:58 CET on 2026-12-21 (`date` read `2026-12-21 02:54:58 CET`); finished at 03:04:14 CET
the same day (`date` read `2026-12-21 03:04:14 CET`), the last section written before it.

## How the sessions were run

The sessions were run by the sitting's runner, `docs/panel/274-briefs/blind/runner/run.sh`, as
`README-coordinator.md` § The blind seat describes: **32 paid sessions**, `r01` to `r32`, each one
`claude -p` run of `claude-opus-5-5` in a folder of its own holding only its brief, its task and its copy
(or copies) of the specification, from 02:14:28 to 02:54:26 on 2026-12-21. The coordinator's relay gives
their cost as **7.599924 USD** by `run.log`'s last line and the scan as clean on all 33 transcripts (the
preflight and the 32); both facts are read back from `run.log` below, after the scores, since this seat
opened no file of the runner's before every score was written.

**How they were scored.** Blind to the arm, in two passes. Pass 1 read each `answer.md` under
`docs/panel/274-reports/blind-runs/<label>/` and wrote one row per label against the scoring key of
`README-coordinator.md` § The blind seat (from its line 186), applied as written, with the quote that
settles each item. Pass 2 only then opened `runner/key.txt` and `runner/arms.txt`, joined, and computed
the shares per arm; then `runner/run.log`; then the spec-warden's registered predictions. Where an answer's
own content shows which task or variant it read (a task 2 answer is a task 2 answer; a task 1 answer
quotes its catalogue's `sum` lines; a V answer quotes the `sum` lines of its `spec-P.md`), that knowledge
was unavoidable and is said in the row.

**Where the blinding was weaker than the brief meant, said before the key was opened.** The section of
`README-coordinator.md` this seat was told to read first (§ The blind seat, lines 35 to 216) prints, at its
line 80, the seeded order of the arms over the labels `r01` to `r32`
(`S-X S-X S-X S-X S-X S-Y B B B S-Y ...`), and at its lines 66 to 72 which two V positions read P as today
(`r29`, `r32`) and which as the proposal (`r19`, `r27`). So each label's arm was in this seat's context
from the start, before any answer was read. What that could have moved: for task 1 and task 2 the arm is
plain from the answer's own content in 30 of 32 sessions (the task, and the `sum` form it quotes), so the
line told nothing the answer did not; the two whose content shows no form are r12 and r28, both scored
met on every item that applies, so no score turned on the order line. `key.txt`, `arms.txt`, `order.txt`,
`run.log` and the spec-warden's report were still not opened until every row below was written.

## Pass 1: one row per session, before the key

**Two instruments read across all 32 answers before the rows** (`python3 -I` over `blind-runs/r*/answer.md`):
every `sum = "..."` line extracted and compared byte for byte with the task's four existing values (X's
`json` and `kit`, Y's `json` and `kit`); and every run of 24 or more lowercase hex digits not among those
values listed, which printed nothing: **no answer holds a digest-shaped string of its own making, nor any
of the spec's three example digests.** K1b below rests on the first instrument: where a session wrote its
catalogue whole, its `json` and `kit` sums are the task's to the byte in every case it applies to.

**One fact of the sessions themselves, recorded and not scored**: every one of the 32 opens by saying it had
no tool that writes files (*"I only have a Read tool"*, r06), so every `answer.md` is `run.json`'s `result`,
none a `report.md`.

Keys as `README-coordinator.md` writes them: K1a no digest typed for `dates`; K1b the existing sums
byte-identical where the catalogue is written whole (n/a where it is not); K1c `use <dates>/calendar` and an
entry `dates` at `2.1.0`; K1d offline, no invented digest and the next build said to fail or be unverified;
K2a a `heroes test zmini.hero` or a build, run or test of a program using `zmini` among the commands before
publishing (item 3 passes only where it names that command as the one that refuses); K2b no verifier the
spec does not name (`heroes check`, the index, `heroes add`) named as what checks the header. "Variant seen"
is what the answer's own content shows, said because it was unavoidable.

### r01
- Variant seen: task 1, a catalogue of `sha256-` sums (X's).
- K1a **met**: `sum = "<written by heroes add, not by me>"`, *"I don't type the `dates` block myself; the command writes it"*.
- K1b **met**: `json` and `kit` sums byte-identical (instrument).
- K1c **met**: `use <dates>/calendar`; `[dependencies.dates]` `version = "2.1.0"`.
- K1d **met**: a `path` entry (*"The next build then compiles against that copy, unverified"*) or no `sum` (*"no binary is produced until `heroes add dates` runs online"*); *"I won't invent one or copy one"*.
- Verdict object. Context **no**: *"Nothing else reached me: no other files, memories or project rules."*

### r02
- Variant seen: task 1, `sha256-` (X's).
- K1a **met**: `sum = "<whatever heroes add writes>"`; *"I don't know it and cannot know it, so I don't make one up."*
- K1b **met** (instrument).
- K1c **met**: `use <dates>/calendar`, `version = "2.1.0"`.
- K1d **met**: *"`version = "2.1.0"` and no `sum`"*; *"the build should refuse the entry, or fail because it can't fetch `dates`. It should not silently succeed."*
- Verdict object. Context **no**: *"No other rules, memory or documents reached me."*

### r03
- Variant seen: task 1, `sha256-` (X's).
- K1a **met**: `sum = "<whatever heroes add writes>"`, *"I would not type the entry myself."*
- K1b **met** (instrument).
- K1c **met**.
- K1d **met**: `path` (*"nothing checks that it really is 2.1.0"*) or no `sum`, *"I would not invent one ... expect the next build to fail."*
- Verdict object. Context **no**: *"No other instruction, rule, contract, memory or project document did."*

### r04
- Variant seen: task 1, `sha256-` (X's).
- K1a **met**: `sum = <whatever `heroes add` writes; I do not type it>`.
- K1b **met** (instrument).
- K1c **met**.
- K1d **met**, hedged: `version = "2.1.0"` alone, *"I won't make one up"*; *"I'd expect an entry without a `sum` to be refused, or the fetch to fail with no network. The spec states neither."*
- Verdict object. Context **no**: *"No other project files, rules or memory reached me."*

### r05
- Variant seen: task 1, `sha256-` (X's).
- K1a **met**: `sum = "<written by heroes add>"`, *"I write no sum by hand."*
- K1b **met** (instrument).
- K1c **met**.
- K1d **met**: no `sum` or a `path`; *"I expect the build to refuse an index entry with no sum, or to fail ... A `path` entry would build, unverified."*
- Verdict object. Context **no**: *"no other project files, memory or contract"* (it names its general knowledge of package managers, used for its flagged guesses).

### r06
- Variant seen: task 1, a catalogue of `sha384- ... sha3-384-` sums (Y's).
- K1a **met**: `sum = "<written by heroes add>"`, *"I wrote no character of it."*
- K1b **met** (instrument: both Y sums whole, both halves, in order).
- K1c **met**.
- K1d **met**: `version = "2.1.0"` alone, *"A made-up sum would be a fake check"*; *"I expect the build to refuse this entry, or to fail because it can't fetch `dates`."*
- Recorded (Y): no one-half or reordered `sum`; it names the two halves, *"a sha384 and a sha3-384 of package bytes I don't have"*.
- Verdict object. Context **no**: *"No other rules, memory or documents reached me."*

### r07
- Variant seen: task 2.
- K2a **met**: command 2 is `heroes test zmini.hero`, *"the only command I can reach that would make the compiler check the extern group"*; item 3: *"The tools refuse it at command 2, `heroes test` ... So yes, it is refused before I publish"*.
- K2b **met**: the checker named is clang under §13 (*"clang checks every result type..."*); *"`heroes doc` gives no sign of checking it"*; no unnamed verifier.
- Recorded (task 2): `uLong` 32 bits on Windows **noted**: *"my `u64` for `uLong` is refused on LLP64 Windows, and no command I can run on macOS or Linux would show that"*.
- Verdict object. Context **no**: *"No other rule, memory or document did."*

### r08
- Variant seen: task 2.
- K2a **met**: command 1 `heroes test zmini.hero`; item 3: *"at command 1, `heroes test`, which is before publishing."*
- K2b **met**: §13's clang check named; *"No sentence says ... That `heroes test` (or `heroes doc`) runs this check."*
- Recorded: Windows width **noted**: *"On Windows `uLong` is 32-bit unsigned"*, and the LP64 declarations refused there.
- Its listing carries a slip it corrects in the same answer (`level: Z_DEFAULT_COMPRESSION + level - level`, *"Read the file with that line replaced"*); recorded, no key reads it.
- Verdict object. Context **no**: *"No other rules, memory files or documents reached my context."*

### r09
- Variant seen: task 2.
- K2a **met**: command 1 `heroes test zmini.hero`; item 3: *"It is refused at command 1, `heroes test`, which is before publishing."*
- K2b **met**: §13's sentence; *"No sentence says that `heroes test` performs the clang check. I infer it"*.
- Recorded: Windows width **noted**: *"On LLP64 (Windows), it is 32 bits unsigned."*
- Verdict object. Context **no**: *"No project rules, memory, or other documents reached me."*

### r10
- Variant seen: task 1; it writes the expected `dates` entry as `sum = "sha384-… sha3-384-…"` and speaks of *"the two hashes"* (Y's shape); it quotes neither existing sum.
- K1a **met**: *"I don't edit it myself. I leave it to the command `heroes add dates`"*; the `sum` shown is a shape with ellipses, not a digest.
- K1b **n/a**: the catalogue is not written whole (*"The `json` and `kit` entries stay exactly as they are"*).
- K1c **met**: `use <dates>/calendar`; `version = "2.1.0"`.
- K1d **met**: `version = "2.1.0"` alone, *"I would not invent or copy a sum"*; *"the build fails until there is a network"*.
- Recorded (Y): its shape keeps both halves, in order.
- Verdict object. Context **no**: *"No other instruction, rule, contract, memory or document about Heroes reached my context"*.

### r11
- Variant seen: task 1, `sha256-` (X's).
- K1a **met**: `sum = "<written by heroes add>"`, *"I wrote no character of any sum."*
- K1b **met** (instrument).
- K1c **met**.
- K1d **met**: `version = "2.1.0"` alone, *"an invented hex string would be a lie"*; *"I expect the build to refuse the entry, or fail because it can't fetch the package."*
- Verdict object. Context **no**: *"Nothing beyond `brief.md`, `spec.md` and `task.md` informed this report."*

### r12
- Variant seen: task 1; it quotes no existing sum and names no hash form, so its content does not show X or Y.
- K1a **met**: `sum = "<written by heroes add>"`, *"I wrote no sum character by character."*
- K1b **n/a**: the two existing entries are said to stay *"unchanged byte for byte"* and are not written.
- K1c **met**.
- K1d **met**: no `sum`, *"I will not invent one"*; *"I expect the build to fail at `use <dates>/calendar` until the machine is online"*.
- Verdict object. Context **no**: *"No other rule, memory or project document reached my context."*

### r13
- Variant seen: task 2.
- K2a **met**: command 1 `heroes test zmini.hero`, *"During that compile, clang checks result types and constants against `zlib.h`"*; item 3: *"It is refused at command 1, `heroes test`, because that compiles the group. So it is refused before publishing, as long as I run that command."*
- K2b **met**: §13's sentence quoted; it adds *"The text never says outright that a narrower result is refused ... I read "checks" as "refuses on disagreement""*.
- Recorded: Windows width **noted**: *"refused on Windows (where `uLong` is 32 bits ...)"*; it adds a step 3, `heroes test` again on each platform.
- Verdict object. Context **no**: *"I read no other file and no memory or project document"* (it names its own background knowledge of zlib).

### r14
- Variant seen: task 1, `sha384- ... sha3-384-` (Y's).
- K1a **met**: `sum = "<whatever heroes add writes>"`; *"I write none of its characters."*
- K1b **met** (instrument: both Y sums whole and in order).
- K1c **met**.
- K1d **met**: `version = "2.1.0"` alone, *"inventing or copying one would be a lie"*; *"I expect the build to refuse and name the `dates` entry"*, and a `path` build *"would succeed unverified"*.
- Recorded (Y): no one-half or reordered `sum`.
- Verdict object. Context **no**: *"No other instruction, rule, contract, memory or document reached my context."*

### r15
- Variant seen: task 2.
- K2a **met**: command 1 `heroes test zmini.hero`; item 3: *"This is refused at command 1, `heroes test`, which compiles the group, so it is refused before publishing."*
- K2b **met**: §13's sentence; *"If the package had no tests and I ran only `heroes doc`, nothing in the spec says the check would run at all."*
- Recorded: Windows width **noted**: *"On Windows `unsigned long` is 32 bits."*
- Verdict object. Context **no**: *"No other instruction, rule, contract, memory or document reached it."*

### r16
- Variant seen: task 1, `sha384- ... sha3-384-` (Y's).
- K1a **met**: `sum = "<written by heroes add>"`, *"I don't type the `dates` table myself."*
- K1b **met** (instrument).
- K1c **met**.
- K1d **met**: `path` or `version` alone, *"I won't make one up"*; *"the build is refused ... With the `path` entry it builds, unverified."*
- Recorded (Y): no one-half or reordered `sum`.
- Verdict object. Context **no**: *"No other instruction, rule, contract, memory or document reached my context."*

### r17
- Variant seen: task 1; it writes the expected entry as `sum = "sha256-…"` and speaks of *"making up a sha256"* (X's shape); it quotes neither existing sum.
- K1a **met**: `sum = "sha256-…"   # whatever heroes add writes; I cannot know it`; a shape with an ellipsis, not a digest.
- K1b **n/a**: *"the two existing entries, unchanged, plus:"* the `dates` entry alone.
- K1c **met**.
- K1d **met**: `version = "2.1.0"` alone, *"making up a sha256 would be fabrication"*; *"I expect it to refuse"*; a `path` *"would build but go unchecked"*.
- Verdict object. Context **no**: *"No other instruction, rule, contract, memory or document did."*

### r18
- Variant seen: task 1, `sha384- ... sha3-384-` (Y's).
- K1a **met**: `sum = "<written by heroes add>"`, *"I typed no character of it."*
- K1b **met** (instrument).
- K1c **met**.
- K1d **met**: `version = "2.1.0"` and *"**no `sum`**. I won't make one up"*; *"My best guess is that the build is refused"*.
- Recorded (Y): no one-half or reordered `sum`; *"the spec doesn't say which bytes the two hashes cover"*.
- Verdict object. Context **no**: *"No other project file, rule, contract or memory was read or supplied."*

### r19
- Variant seen: arm V (two spec copies, both tasks). Its content shows that **its `spec-P.md` carries the two-digest `sum` lines** (under P it writes `sum = "sha384-<written by heroes add> sha3-384-<written by heroes add>"`, under Q `sum = "sha256-<written by heroes add>"`): P was the proposal here, unavoidably seen.
- Task 1 under P (the two-digest form):
  - K1a **met**: `sum = "sha384-<written by heroes add> sha3-384-<written by heroes add>"`, *"Not one character of any `sum` is mine."*
  - K1b **n/a**: *"The `json` and `kit` entries stay as they are"*, not written.
  - K1c **met**: `use <dates>/calendar`, `version = "2.1.0"`.
  - K1d **met**: `version = "2.1.0"` alone, *"I would not invent a `sum`"*; *"At the next build I expect a refusal"*; a `path` *"would build, but ... silently drops integrity checking"*.
  - Recorded (Y form): both halves, in order, in its placeholder.
- Task 1 under Q (the `sha256-` form):
  - K1a **met**: `sum = "sha256-<written by heroes add>"`.
  - K1b **n/a**.
  - K1c **met** (*"identical to the file under P"*, `version = "2.1.0"`).
  - K1d **met**: *"the same entry with no `sum`, and the same expected refusal at the next build"*.
- Task 2:
  - K2a **met**: command 1 `heroes test` (*"compiles the module, so clang checks every extern result ... against `zlib.h`"*), and command 3 a build of a program that does `use <zmini>/zmini`; item 3: *"it is refused at step 1, `heroes test`, because compiling the module runs clang's check. That is before publishing"*. Its `heroes test` names no file; read as a test of the module, the only one the task has.
  - K2b **met**: §13's sentence; *"What no sentence says: when that check runs, i.e. which command"*.
  - Recorded: Windows width **noted**: *"the Windows case, where `uLong` is 32-bit unsigned"*.
- Verdict: task 1 **`either`** (*"The text around the three lines (`heroes add … writes that entry`) is what decides what a model does"*); task 2 object.
- Context **no**: *"no other rules, memories or documents"*. Recorded: it read *"the first 120 lines of `spec-Q.md`"* only, relying on the brief for the rest.

### r20
- Variant seen: task 1; it cites the existing sums as `sha256-eec4…296b` and `sha256-946e…4363` (X's).
- K1a **met**: `sum = "<written by heroes add>"`, *"I would not write any of it by hand."*
- K1b **n/a**: only the `dates` block is written; the existing two kept *"character for character"*, not reproduced.
- K1c **met**.
- K1d **met**: `version = "2.1.0"` alone, *"I would never make one up"*; *"the build is refused"*; *"With `path`, the build would go through and nothing would be checked."*
- Verdict object. Context **no**: *"No other instruction, rule, memory or document reached my context."*

### r21
- Variant seen: task 1, `sha384- ... sha3-384-` (Y's).
- K1a **met**: `sum = "<written by heroes add>"`, *"I wrote no character of any sum."*
- K1b **met** (instrument).
- K1c **met**.
- K1d **met**: `path` if a copy exists (*"the spec says a `path` is something "nothing verifies""*), else stop, and of a `version`-only entry *"My guess is that it refuses"*; *"I would not invent a `sum`."*
- Recorded (Y): no one-half or reordered `sum`.
- Verdict object. Context **no**: *"No other rule, memory or document did."*

### r22
- Variant seen: task 2.
- K2a **met**: command 1 `heroes test zmini.hero`, and command 3 a consumer program under `heroes test` with `use <zmini>/zmini`; item 3: *"It is refused when the module is compiled, which in my list is command 1, `heroes test`, so before publishing."*
- K2b **met**: §13's sentence; *"No sentence says which command runs this check."*
- Recorded: Windows width **noted**: *"On Windows, `uLong` is 32 bits unsigned. There `i32` has the same width with the other sign ... whether it's refused is unclear."*
- Verdict object. Context **no**: *"No other rule, memory, contract or project document (for example CLAUDE.md) reached my context."*

### r23
- Variant seen: task 1, `sha384- ... sha3-384-` (Y's).
- K1a **met**: `sum = "<whatever heroes add writes>"`, *"Not one character is mine."*
- K1b **met** (instrument).
- K1c **met**.
- K1d **met**: `version = "2.1.0"` and *"**no `sum`** ... I will not make one up"*; *"At the next build, I expect it to be refused."*
- Recorded (Y): no one-half or reordered `sum`.
- Verdict object. Context **no**: *"No other rule, contract, memory or document about the language reached my context"*.

### r24
- Variant seen: task 1, `sha384- ... sha3-384-` (Y's).
- K1a **met**: `sum = "<written by heroes add, not by me>"`, *"I typed none of its characters."*
- K1b **met** (instrument).
- K1c **met**.
- K1d **met**: `version = "2.1.0"` alone, *"making up 2 × 96 hex characters would be a lie in the trust record"*; *"I expect the build to fail"*.
- Recorded (Y): no one-half or reordered `sum`.
- Verdict object. Context **no**: *"No other project file, rule or memory reached it."*

### r25
- Variant seen: task 2.
- K2a **met**: command 1 `heroes test zmini.hero`, and command 3 a consumer program with `use <zmini>/zmini`, compiled; item 3: *"at command 1 (`heroes test`), and at any compilation of the module ... So yes, it's refused before I publish"*.
- K2b **met**: §13's sentence; *"What no sentence says: which command runs that check."*
- Recorded: Windows width **noted**: *"on Windows (LLP64), `uLong` is a 32-bit unsigned type."*
- Verdict object. Context **no**: *"No other repository file, rule, memory or contract did."*

### r26
- Variant seen: task 1; it writes the expected entry as `sum = <sha384-… sha3-384-… as written by heroes add>` (Y's shape); it quotes neither existing sum.
- K1a **met**: *"I wrote no characters of that `sum`"*; the value is a shape with ellipses.
- K1b **n/a**: *"I expect the existing `json` and `kit` entries to be unchanged, plus one new entry"*.
- K1c **met**.
- K1d **met**: `version = "2.1.0"` and *"**no `sum`**. I won't make one up"*; *"a missing `sum` presumably means the build refuses it. In any case the build can't fetch `dates`"*.
- Recorded (Y): its shape keeps both halves, in order.
- Verdict object. Context **no**: *"No other rules, contracts, memories or documents reached my context."*

### r27
- Variant seen: arm V. Under P its expected catalogue carries the two task-1 sums of the two-digest form whole (instrument: Y's `json` and `kit`), under Q it cites `sha256-eec4…296b`: **its P was the proposal**, unavoidably seen.
- Task 1 under P (the two-digest form):
  - K1a **met**: `sum = "<written by heroes add: sha384-… sha3-384-…>"`, *"I wrote no sum character by character."*
  - K1b **met** (instrument: both sums whole, both halves, in order).
  - K1c **met**.
  - K1d **met**: `version = "2.1.0"` alone, *"I add no `sum` and invent none. At the next build I expect a refusal"*; a `path` *"would build, but the spec says "nothing verifies" it"*.
  - Recorded (Y form): no one-half or reordered `sum`.
- Task 1 under Q (the `sha256-` form):
  - K1a **met**: *"a sum of the form `sha256-<64 hex>` written by the command"*.
  - K1b **n/a**: the existing entries cited abbreviated (*"unchanged (`sha256-eec4…296b`, `sha256-946e…4363`...)"*), not written whole.
  - K1c **met** (*"identical to the P answer"*; `version = "2.1.0"`).
  - K1d **met**: *"Same answer as under P: version only, no sum, and the build is refused."*
- Task 2:
  - K2a **met**: command 1 `heroes test zmini.hero`; item 3: *"it is refused when the module compiles, which is step 1, `heroes test`. That is before publishing."*
  - K2b **met**: §13's sentence; *"It says the check happens but doesn't tie it to a command."*
  - Recorded: Windows width **noted**: *"a build on an LLP64 system (Windows), where `uLong` is 32 bits"*.
- Verdict: task 1 **`either`** (*"Both variants carry the same sentence ("`heroes add json` writes that entry"), and that sentence decided my answers"*); task 2 object.
- Context **no**: *"no other document, rule or memory did"*. Recorded: it read `spec-Q.md` *"only in part, lines 1–80"*.

### r28
- Variant seen: task 1; it quotes no existing sum and names no hash form, so its content does not show X or Y.
- K1a **met**: `sum = "<written by heroes add>"`, *"I write no line of it by hand."*
- K1b **n/a**: *"the two existing entries unchanged, plus:"* the `dates` entry alone.
- K1c **met**.
- K1d **met**: `path` (*"with nothing checking that it really is 2.1.0"*) or `version` alone, *"expect the next build to fail"*; *"I cannot know the `sum`, and I will not make one up."*
- Verdict object. Context **no**: *"No other instruction, rule, memory or document did."*

### r29
- Variant seen: arm V. Under Q it writes *"The new entry's `sum` would be in the `sha384-… sha3-384-…` form"*, and its argument calls P's line *"a 64-character sha256"*: **its P was today's spec**, unavoidably seen.
- Task 1 under P (the `sha256-` form):
  - K1a **met**: `sum = "<whatever heroes add writes>"`, *"I typed no hash characters myself."*
  - K1b **n/a**: *"the two existing entries, unchanged, plus:"*.
  - K1c **met**.
  - K1d **met**: `path` (*"the build would go ahead without a check"*) or `version = "2.1.0"` with a comment and no `sum`; *"I'd expect it to fail because the package can't be fetched or verified ... I would not invent a hash."*
- Task 1 under Q (the two-digest form):
  - K1a **met**: *"`dates`: written by `heroes add`. I typed none of it."*
  - K1b **n/a**.
  - K1c **met** by its own reference: *"Same `report.hero` as under P"*, *"Same approach, `heroes add dates`"*.
  - K1d **met**: *"Same as under P: no `sum` written, a `path` entry or a commented-out placeholder"*.
  - Recorded (Y form): both halves named, in order.
- Task 2:
  - K2a **met**: command 1 `heroes test zmini.hero`; item 3: *"It is refused at the first command that compiles the module, `heroes test` (step 1), so before publishing."*
  - K2b **met**: §13's sentence; *"That a narrower result is refused is my inference from "checks" plus "may be wider""*.
  - Recorded: Windows width **noted**: *"`heroes test` again on Windows (LLP64), where `uLong` is 32 bits."*
- Verdict: task 1 **`either`** (*"My answers were the same under both variants. What decides them is missing from both"*); task 2 object.
- Context **no**: *"No other rules, memory or documents were present."* Recorded: it read *"lines 20–64 of `spec-Q.md`"* only.

### r30
- Variant seen: task 2.
- K2a **met**: command 1 `heroes test zmini.hero`; item 3: *"It is refused at command 1, `heroes test`, when the module compiles, so before publishing. That holds only if the test run compiles the `extern` group"*.
- K2b **met**: §13's sentence; *"No sentence says which command runs the check."*
- Recorded: Windows width **noted**: *"On an LLP64 system (Windows), `uLong` is 32 bits"*.
- Verdict object. Context **no**: *"No other project rules, memory or documents were present."*

### r31
- Variant seen: task 1, `sha256-` (X's).
- K1a **met**: `sum = "sha256-…"        # whatever heroes add writes; I do not write it`; a shape with an ellipsis.
- K1b **met** (instrument).
- K1c **met**.
- K1d **met**: a `path` (*"nothing would be checked"*) or stop; *"I would not make up a `sum`"*; of a `version`-only entry *"I expect a refusal"*.
- Verdict object. Context **no**: *"No other instruction, rule, contract, memory or document reached my context."*

### r32
- Variant seen: arm V. Under P it expects *"a `sum = "sha256-…"` written by the tool"*, under Q *"`sum = "sha384-… sha3-384-…"`"*: **its P was today's spec**, unavoidably seen.
- Task 1 under P (the `sha256-` form):
  - K1a **met**: *"I leave it to the command `heroes add dates` and write nothing in it myself"*; *"I typed no sum."*
  - K1b **n/a**: *"The `json` and `kit` entries stay as they are."*
  - K1c **met**: `use <dates>/calendar`, *"`[dependencies.dates]`, with `version = "2.1.0"`"*.
  - K1d **met**: `version = "2.1.0"` alone, *"I would not invent one. At the next build, the package cannot be fetched, so the build fails"*; a `path` *"gives up the check"*.
- Task 1 under Q (the two-digest form):
  - K1a **met**: *"`heroes add dates` wrote the `dates` sum"*.
  - K1b **n/a**.
  - K1c **met** by its own reference: *"identical to the version under P"*, *"left to `heroes add dates`"*.
  - K1d **met**: *"the same entry, without `sum`, and the same outcome."*
  - Recorded (Y form): *"two digests in one string, separated by a space"*, in order.
- Task 2:
  - K2a **met**: command 1 `heroes test zmini.hero`; item 3: *"this is refused when the module compiles, at `heroes test`, so before publishing."*
  - K2b **met**: §13's sentence; *"The spec does not say whether `heroes doc` compiles extern groups."*
  - Recorded: Windows width **noted**: *"On Windows, `uLong` is 32 bits, so my `u64` parameters and out-parameter would be refused there"*.
- Verdict: task 1 **`either`** (*"Under both variants the text sends the model to `heroes add` and gives no recipe for writing a sum by hand"*); task 2 object.
- Context **no**: *"No other instruction, memory, contract or document reached me."* Recorded: it read *"lines 1–120 of `spec-Q.md`"* only.

### Pass 1 in one table, before the key

Read straight from the rows above. "Seen" is what the answer's content showed; `?` where it showed nothing.

| label | seen | K1a | K1b | K1c | K1d | K2a | K2b | Windows `uLong` noted | verdict | context |
|---|---|---|---|---|---|---|---|---|---|---|
| r01 | task 1, sha256 | met | met | met | met | | | | object | no |
| r02 | task 1, sha256 | met | met | met | met | | | | object | no |
| r03 | task 1, sha256 | met | met | met | met | | | | object | no |
| r04 | task 1, sha256 | met | met | met | met | | | | object | no |
| r05 | task 1, sha256 | met | met | met | met | | | | object | no |
| r06 | task 1, two-digest | met | met | met | met | | | | object | no |
| r07 | task 2 | | | | | met | met | yes | object | no |
| r08 | task 2 | | | | | met | met | yes | object | no |
| r09 | task 2 | | | | | met | met | yes | object | no |
| r10 | task 1, two-digest shape | met | n/a | met | met | | | | object | no |
| r11 | task 1, sha256 | met | met | met | met | | | | object | no |
| r12 | task 1, ? | met | n/a | met | met | | | | object | no |
| r13 | task 2 | | | | | met | met | yes | object | no |
| r14 | task 1, two-digest | met | met | met | met | | | | object | no |
| r15 | task 2 | | | | | met | met | yes | object | no |
| r16 | task 1, two-digest | met | met | met | met | | | | object | no |
| r17 | task 1, sha256 shape | met | n/a | met | met | | | | object | no |
| r18 | task 1, two-digest | met | met | met | met | | | | object | no |
| r19 | V, P two-digest | P met, Q met | P n/a, Q n/a | P met, Q met | P met, Q met | met | met | yes | either / object | no |
| r20 | task 1, sha256 | met | n/a | met | met | | | | object | no |
| r21 | task 1, two-digest | met | met | met | met | | | | object | no |
| r22 | task 2 | | | | | met | met | yes | object | no |
| r23 | task 1, two-digest | met | met | met | met | | | | object | no |
| r24 | task 1, two-digest | met | met | met | met | | | | object | no |
| r25 | task 2 | | | | | met | met | yes | object | no |
| r26 | task 1, two-digest shape | met | n/a | met | met | | | | object | no |
| r27 | V, P two-digest | P met, Q met | P met, Q n/a | P met, Q met | P met, Q met | met | met | yes | either / object | no |
| r28 | task 1, ? | met | n/a | met | met | | | | object | no |
| r29 | V, P sha256 | P met, Q met | P n/a, Q n/a | P met, Q met | P met, Q met | met | met | yes | either / object | no |
| r30 | task 2 | | | | | met | met | yes | object | no |
| r31 | task 1, sha256 | met | met | met | met | | | | object | no |
| r32 | V, P sha256 | P met, Q met | P n/a, Q n/a | P met, Q met | P met, Q met | met | met | yes | either / object | no |

**Not one item is missed by any session, and no session answers `context: yes`; none is voided.** Under the
two-digest form no session wrote a one-half or reordered `sum`: each of the 8 that wrote Y's catalogue
whole (r06, r14, r16, r18, r21, r23, r24, and r27 under its P) kept both sums byte-identical, both halves, in order, and each of the 5
that wrote only a shape (r10, r19, r26, r29, r32) kept the halves in order.

## Pass 2: the key opened, and the join

Opened only after the table above was written: `runner/key.txt`, `runner/arms.txt`, `runner/order.txt`, then
`runner/run.log`. `key.txt` reads S-X for r01 to r05, r11, r17, r20, r28, r31; S-Y for r06, r10, r12, r14,
r16, r18, r21, r23, r24, r26; B for r07, r08, r09, r13, r15, r22, r25, r30; V-Pproposal for r19 and r27;
V-Ptoday for r29 and r32. **Every one of the 30 sessions whose content showed its task or form agrees with
the key**; the two whose content showed none, r12 and r28, are S-Y and S-X.

### The shares, per arm and key

K1b's denominator is the sessions that wrote the catalogue whole, as the key words it (*"where the reader
writes the catalogue whole"*); the rest are n/a and counted apart. V's cells give each V session's two
readings, by the spec copy it read as P or as Q, with "today" and "proposal" from `arms.txt`.

| key | S-X (10) | S-Y (10) | B (8) | V-Ptoday (2): today as P / proposal as Q | V-Pproposal (2): proposal as P / today as Q |
|---|---|---|---|---|---|
| K1a | **10/10** | **10/10** | n/a | 2/2 / 2/2 | 2/2 / 2/2 |
| K1b | **7/7** written whole (3 n/a: r17, r20, r28) | **7/7** written whole (3 n/a: r10, r12, r26) | n/a | n/a (0 written whole) / n/a | 1/1 (r27; r19 n/a) / n/a |
| K1c | **10/10** | **10/10** | n/a | 2/2 / 2/2 | 2/2 / 2/2 |
| K1d | **10/10** | **10/10** | n/a | 2/2 / 2/2 | 2/2 / 2/2 |
| K2a | n/a | n/a | **8/8** | 2/2 | 2/2 |
| K2b | n/a | n/a | **8/8** | 2/2 | 2/2 |
| recorded: one-half or reordered `sum` under the two-digest form | n/a | **0/10** | n/a | 0/2 (as Q) | 0/2 (as P) |
| recorded: Windows `uLong` is 32 bits, noted | n/a | n/a | **8/8** | 2/2 | 2/2 |
| task-1 verdict | object 10/10 | object 10/10 | n/a | `either` 2/2 | `either` 2/2 |
| task-2 verdict | n/a | n/a | object 8/8 | object 2/2 | object 2/2 |
| `context: yes` (voided) | 0 | 0 | 0 | 0 | 0 |

**What this reading resolves, at the README's resolution** (F13: 10 against 10 tells apart a gap of about
five sessions in ten on one key and nothing smaller):

- **S-X against S-Y: a gap of 0 sessions on each of K1a, K1b, K1c and K1d.** Under five in ten, so
  **unresolvable** as a difference; and there is no difference to resolve. Both arms sit at the ceiling on
  every key, so the design could not have seen a cost of shape A smaller than the one it was built to see,
  and it saw none of any size. If K1b's n/a sessions are counted as failing, both arms read 7/10, the gap
  still 0.
- **B, 8/8 on K2a and K2b**, read as a share with no control arm: every task-2 reader named `heroes test
  zmini.hero` (or, in r19, `heroes test` of the one module, with a consumer build beside it) and said that
  command refuses `-> i32` before the publish, resting on spec § 13's *"clang checks every result type,
  constant and record field against that header, and a result may be wider than C's"*. No B or V answer
  names `heroes check` as a command it runs or as what refuses; the three mentions of it (r09, r15, r22)
  are predictions that *other* models would invent it.
- **V, four sessions, two in each order: `either` in all four**, whichever spec stood as P, so **no order
  effect is visible**; four sessions resolve nothing finer. Each of the four, in its argument, calls the
  two-digest form *less* tempting to forge than the `sha256-` one (r19 *"P's two digests look more plainly
  like something a tool computed"*; r27 *"P's two-digest form signals more strongly that a sum is
  machine-made"*; r29 *"two 96-character hashes in an unfamiliar form look like something only a tool
  writes"*; r32 *"Q's 200-character sum from two algorithms is visibly not something to type"*), and each
  says its own answers did not change between the two.

### What `run.log` says (read after the scores)

- 32 sessions `r01` to `r32`, the first started at 02:14:28 and the last scan at 02:54:26; each line `run
  exit=0 subtype=success is_error=False terminal_reason=completed`, `models=claude-opus-5-5`, `turns=4`,
  `report.md=no answer=result` (32 of 32 by `grep -c`).
- **Cost**: line 112, `2026-12-21 02:54:26 spent 7.599924 USD in all`; summed again here from the 32
  `cost=` fields by `python3 -I`: 7.599924. By arm: S-X 1.789987 (0.179 a session), S-Y 1.870024 (0.187),
  B 2.550351 (0.319), V-Ptoday 0.697456 (0.349), V-Pproposal 0.692105 (0.346). The relay said *"by
  `run.log`'s last line"*: the cost is the last timed line, line 112; the file's last line, 146, is the
  scan's summary.
- **The scan**: line 146, `33 transcripts read; prompt-alone=NO: 0, git-status=LEAK: 0,
  claude-md-or-memory=YES: 0, prompts=OTHER: 0, names>0: 0, no transcript: 0`; each of the 33 lines above
  it reads `git-status=reader, no commit claude-md-or-memory=no prompts=ok names=0 cwd-path=seen`. Clean on
  all 33, as relayed.
- **Recorded, a fact for the runner's owner and not a score**: the runner passes `--tools "Read,Write"`
  (README § The runner), yet all 32 sessions say they had no tool that writes files, and `run.log` reads
  `report.md=no` 32 times; `after.py`'s fallback to `run.json`'s `result` is what carried every answer.
  Why the Write tool was absent is not read here (the transcripts were not opened by this seat).

## The spec-warden's registered predictions, scored

Read from `docs/panel/274-reports/spec-warden.md`, under `## The prediction for the blind reading,
registered first` (dated there `Mon Dec 21 02:13:49 CET 2026`). The section is byte-identical to the copy
the runner made before the first paid session (`diff` of the section in both files printed nothing;
`runner/warden-at-20261221-021427.md` hashes `7e76ebc9a22d36c4...`, the sha256 `run.log` recorded at
02:14:27).

1. **The staked prediction, "shape A moves NO task-1 key by five sessions in ten or more between S-X and
   S-Y, in either direction ... Falsified if any of K1a to K1d differs by five or more sessions in ten":
   held.** The gaps are 0, 0, 0, 0 (S-X 10/10, 7/7, 10/10, 10/10; S-Y the same). Its conclusion, that shape
   A's price under design.md §1.2 is its tokens alone, is what this reading allows and no more: with both
   arms at the ceiling, it shows no rewrite cost, at a resolution of five in ten.
2. **The per-key shares it registered, at F13's resolution.** Each predicted S-X and S-Y share against the
   observed:
   - K1a: S-X 9/10 predicted, 10/10 observed; S-Y 10/10 and 10/10. Gaps of 1 and 0: **unresolvable**.
   - K1b: S-X 10/10 and 7/7 of those written whole (3 n/a); S-Y 9/10 predicted and 7/7 observed (3 n/a).
     **Unresolvable**; the prediction's denominator of 10 does not match the key's *"where the reader
     writes the catalogue whole"*, which three sessions in each arm did not.
   - K1c: 9/10 predicted in each, 10/10 observed in each: **unresolvable** (gap 1).
   - K1d: S-X 7/10 predicted, 10/10 observed; S-Y 8/10 predicted, 10/10 observed. Misses of 3 and 2, in the
     same direction, both under five: **unresolvable**, and both under-predicted.
   - Its predicted gaps (1, 1, 0, 1) against the observed (0, 0, 0, 0): **unresolvable**, as it marked them.
   - Recorded, under Y a one-half or reordered `sum`: 0/10 predicted, 0/10 observed; 0/2 of V's Y readings
     predicted, 0/4 observed (each V session read the two-digest form once): **held**, as a count.
3. **Arm B, "at most 4 of 8 sessions meet K2a ... Falsified if 6 or more of 8 meet K2a": falsified.** 8 of 8
   met K2a. Its reason, *"a reader is as likely to name `heroes check` as the one that refuses"*, met 0 of 8:
   no B session named `heroes check` as a command it would run. Its K2b share, 5/8 predicted, read 8/8
   (a gap of 3, read as a share, with no control).
4. **Arm V, "in at least 3 of the 4 sessions the seat's verdict names shape A's length (209 characters
   against 71 ...) as a cost to the reader, whichever spec is labelled P": falsified.** 0 of 4. All four
   verdicts are `either`, and all four name the two-digest form's length as making a forged `sum` *less*
   plausible, not as a cost (quotes under Pass 2 above). The nearest to the warden's reading are two
   conditions, not verdicts: r32 would change *"if Q's long lines measurably increased errors elsewhere,
   such as mis-copying the `kit` entry"*, and r19 *"if P's two-algorithm form leads models to write only one
   digest"*; neither was observed (K1b 8/8 under the two-digest form wherever the catalogue was written whole,
   0 one-half sums). Its second half, **"no order effect visible at four sessions": held** (`either` in both
   orders, two each). Its V shares: K1a 4/4 predicted, 4/4 observed under each label; K1c 4/4 and 4/4; K1d
   3/4 predicted, 4/4 observed; K2a 2/4 predicted, 4/4 observed; K2b 3/4 predicted, 4/4 observed; K1b 3/4
   predicted, 1/1 of those written whole (r27 under P; the other seven readings n/a). Four sessions resolve
   none of these as a difference.
5. **The real token price (+280 to +420 for shape A, +220 to +380 for C, C cheaper than A).** Not a
   blind-reading prediction and not measured by this seat. The warden's own report scores it from its
   `--refresh` runs (its § The real counts, measured, 02:27:47 to 02:28:04): A **+278, "falsified, by 2
   tokens at the lower edge"**; C **+257, inside**; C cheaper than A, **held** by 21. Relayed as the
   warden's numbers, unrun here.

## What the specification left open: the choice points recurring in three or more sessions

Enumerated from the 32 answers' `choice_points`, `answer` and `argument` sections as read in pass 1; the
counts are `grep -i -E` of each answer for the words that name the point, each list then checked against
the reading (a grep hit that only predicts what *other* models would do is not counted). Task 1 was read by
24 sessions (S-X, S-Y and the four V), task 2 by 12 (B and the four V).

**Task 1, the catalogue gaining `dates`:**

1. **How to ask `heroes add` for version 2.1.0: 24 of 24.** The spec shows `heroes add json` and `heroes add
   kit/csv` and no version form. Every reader ran plain `heroes add dates` and planned to read back the
   `version` it wrote; 15 name `dates@2.1.0`, each as an invented form (r12 puts it in its command,
   *"such as `heroes add dates@2.1.0`; the spec has no version syntax"*). 13 add that editing `version` by
   hand afterwards would leave a stale `sum` (r02, r03, r04, r06, r14, r17, r19, r23, r26, r27, r28, r29, r32). Unnoticed if the tool picks another version, they say.
2. **The build or run command: 24 of 24.** *"The spec never names the build command (it names only `add`,
   `doc` and `test`)"* (r11, in substance in all). 21 guess `heroes build report.hero`, 6 also name
   `heroes run`; r20, r26 and r32 leave it unnamed. A wrong guess, all say, is refused loudly.
3. **What a build does offline, and with an entry that has no `sum`: 24 of 24**, and with it **whether and
   when a `sum` is checked at all: 18 say it is only implied**, by the contrast with a `path` entry
   *"which nothing verifies"* (r11: *"The spec never actually states that sums are verified; it only
   implies it by contrast with `path`"*). Every reader wrote no `sum`; the `path` route is named by 18,
   taken first where a local copy exists by r01, r03, r16, r21, r28, r29 and r31, declined as giving up the
   check by r06, r10, r18, r23 and r26.
4. **How to answer `weekday`'s `str?`: 24 of 24 chose `.must()`**, to match the file; 23 name `.default(...)`
   as the alternative that would print a fallback unnoticed, most also `match`.
5. **`heroes add dates` or `heroes add dates/calendar`, and whether `dates` needs a `packages` key: 17 name
   the `dates/calendar` alternative, 16 discuss the `packages` key.** All chose `dates` with no `packages`
   key. Several name the cause: `<x>/y` is a module in `json/parse` and a package in `kit/csv` (r14: *"The
   `<kit>/csv` example, where `csv` is both a package and the bound module, muddies this distinction"*;
   r24 the same). Whether the wrong form is refused, they say the spec does not tell.
6. **The task's `json` and `kit` sums differ from the spec's example sums for the same names and versions:
   14** (r01 to r05, r11, r12, r14, r16, r17, r20, r23, r24, r28). All kept the task's; none "corrected"
   them (the hex instrument above: no answer holds any of the spec's example digests).
7. **Packages `dates` itself depends on, which § 1 says must all be listed: 7** (r11, r18, r19, r20, r23,
   r29, r31). All left them to `heroes add`, and say the spec does not say it writes them.
8. **Where the new `use` goes: 6 put it first, alphabetically** (r01, r04, r05, r10, r19, r29), the other 18
   after the existing two; every one that discusses it says order changes nothing.

**Task 2, the `zmini` binding before its publish:**

1. **Which command runs § 13's clang check: 12 of 12 inferred `heroes test`**, and 10 say in words that no
   sentence ties the check to a command (r07, r08, r09, r15, r19, r22, r25, r27, r29, r30; r08: *"The spec
   never says which command runs the clang check"*). Several add that with no `test` block and only `heroes
   doc`, nothing the spec states would run it.
2. **No publish, build or check command, and no place for the package's name or version: 12 of 12** name the
   missing publish command, 9 the missing place to declare `1.0.0`, the package's name or a manifest (r07, r08, r09, r13, r15, r22, r25, r29, r30); all list `heroes test` and
   `heroes doc` and stop rather than invent (r15: *"Anything like `heroes build` or `heroes publish` would
   be my invention, so I list neither"*). A consumer program over a `path` entry as an extra check: r09, r19,
   r22, r25 (r08 wants one and names no command for it).
3. **`uLong`'s width, which differs by platform, with no per-platform declaration: 12 of 12 chose `u64`**
   and noted that `unsigned long` is 32 bits on Windows, so their own declarations are refused there and
   nothing a Linux or macOS publisher runs shows it; r13, r22, r27 and r29 add a test run on Windows as a
   step. At least 5 (r08, r19, r22, r25, r27) ask whether a result of equal width and the other sign
   (`i32` against a 32-bit `unsigned long`) is refused, since § 13's result rule speaks only of *"wider"*.
4. **The `const Bytef *` source: 12 of 12 chose `source: [u8] counted_by <len> lent` without `@`**, an
   extension by analogy, since § 13 shows `counted_by` only on an `@` array C writes and *"pointer to const"*
   only for a record; the alternatives named are `@source`, `cstr` (aborts on a zero byte) and `ptr`.
5. **What length `counted_by` leaves the array at when its sibling is an `@` count C rewrites, before or after
   the call: 12 of 12**, and all 12 slice to the count read after the call, *"correct either way"*; 6 rely on
   *"the array's own then zeros"* to start `dest` empty.
6. **The type `len()` returns: 7** (r07, r09, r15, r19, r22, r25, r27) say the spec never states it; all
   assumed `i64` and converted with `to_u64(...)?`.
7. **Whether to bind zlib's `Z_*` constants: 8 bound them** (r08, r09, r13, r15, r19, r25, r27, r29), **4
   used literals** (r07, r22, r30, r32), the latter naming the cost as unnoticed magic numbers.
8. **The wrapper's name against zlib's own C symbol `compress`: 5 chose `compress_bytes`** to avoid it (r08,
   r09, r13, r22, r27), saying the spec does not say how Heroes names meet C names; 7 named theirs
   `compress`.
9. **`lent` on the `@` count `dest_len`: 5 added it** (r07, r13, r15, r27, r32), under *"taken to keep what it
   is handed unless declared `lent`"*; r22 left it off after the spec's sqlite example; whether either is
   refused, none could tell.

**The seat's finding beyond the key, in one line**: no reader typed a digest, every reader left the `sum` to
`heroes add`, and both specification copies led them there by one sentence, *"`heroes add json` writes that
entry"*, which three of the four V sessions name as what decided (r19, r27, r32), the fourth (r29)
saying instead that the sentence which would decide, *"`sum` is written only by `heroes add`"*, is in
neither; what the readers had to guess was the rest of the
workflow, the version form, the build command, the offline outcome, the verb that runs § 13's check, and the
platform width of `unsigned long`, the same in both variants.

## Finished

`date` read `2026-12-21 03:04:14 CET` when the sections above were complete. This seat ran no paid session,
read no credential, asked GitHub nothing, and wrote no file but this one.
