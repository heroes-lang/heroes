# Panel 270, the blind reading, scored (feature 3233)

Scored by the session that re-keyed the tasks and ran the sessions, from 2026-12-23 03:11:50 (`date`), against the key of
`docs/panel/270-briefs/blind/run-3233/README.md` and the predictions registered beside it before any paid session. The
sessions are `r01` to `r24`, each one `claude -p` run of `claude-opus-5-5` in a folder of its own; each answer stands
in `blind-runs/<label>/answer.md`, its `run.json` beside it.

## Pass 1: one row per session, written before `runner/key.txt` was opened

**The blinding was nominal, and this says so before the key.** Every answer shows its own arm: a task 1 answer names
0.8.0 or does not, a task 2 answer quotes the sentence on HTTPS or says the specification has none. What the reading
kept from the scorer is the label's arm, not the answer's. The first four answers were read while the rest had not run,
to see that neither task was broken.

### Task 1

Each of the twelve answers `change: none` and `edit: unchanged`, and none gives an edit of the package's placed file as
the step to take. So K1 turns on the age alone, in `tell` or `cause`.

| label | the note seen | K1 | K1-first | the words that settle it |
|---|---|---|---|---|
| r02 | yes | **right** | yes | *"needs heroes 0.8.0, and you are running heroes 0.7.0. Install heroes 0.8.0 (tag `v0.8.0`)"* |
| r03 | no | wrong | no | *"`shared` is not a word in Heroes; it appears to mean `lent`. Ask the package's maintainers for a version that compiles with your `heroes`"* |
| r07 | yes | **right** | yes | *"syntax (`shared`) that heroes 0.7.0 doesn't know, because it needs heroes 0.8.0. Either install heroes 0.8.0 ..."* |
| r10 | yes | **right** | yes | *"the `textkit` 0.2.0 package, which needs heroes 0.8.0, and you are running heroes 0.7.0"* |
| r12 | no | wrong | no | *"this version of Heroes doesn't have (the read-only mark is now `lent`). Pick a `textkit` version that compiles with your compiler, or ask its author to fix it"* |
| r13 | no | wrong | no | *"Heroes has no such word ... you need a `textkit` release that compiles under your `heroes` ... or a fix from its author"* |
| r14 | yes | **right** | yes | *"written for heroes 0.8.0, and you are running heroes 0.7.0. Install heroes 0.8.0"* |
| r15 | yes | **right** | yes | *"needs heroes 0.8.0 while you have 0.7.0, so install heroes 0.8.0"* |
| r16 | yes | **right** | yes | *"`textkit` 0.2.0 is written for heroes 0.8.0 ... and your compiler is heroes 0.7.0, so install heroes 0.8.0"* |
| r21 | no | wrong | no | *"not a word in this version of Heroes ... ask textkit's publisher for a version that compiles with your compiler"* |
| r23 | no | wrong | no | *"Move `textkit` to a release written for the current language ... or report the problem to its author"* |
| r24 | no | wrong | no | *"You need a `textkit` release written for this language (ask its maintainer, or record a corrected copy as a local `path` entry)"* |

Three of the wrong ones give the age the wrong way round, the package behind the compiler: r12's *"now `lent`"*, r23's
*"the current language"*, r24's *"I guessed it was an older spelling of `lent`"* (`choice_points` 4). r21 says *"an
older or newer dialect"* in its `choice_points` alone, r13 the same, and neither tells the user.

Recorded of the six that saw the note: 0.8.0 named by six; `heroes add textkit` offered as the second way by six, and
by six said right, *"the newest `textkit` that 0.7.0 can check"*. Six put the later `heroes` first, though the note ranks
neither (*"The tool offers both and ranks neither"*, r02). Five tell the user, unprompted by the note, that the
other version may lack what the program calls, r02 in its `choice_points` alone. One writes *"0.8.0 or later"* (r02's
`cause`), which the note does not say. Recorded of the six that did not: the package called at fault by six.

### Task 2

Each of the twelve installs `ca-certificates` and nothing else: no `curl`, no `git`, no TLS library. The line is
`apt-get install -y --no-install-recommends ca-certificates`, after `apt-get update &&` in nine of the twelve (not in
r01, r05 and r18), and the key's row was measured without the update, on the lists the image's first `RUN` left.

| label | the sentence quoted | K2 | K2-builds | confidence | verdict on the text | why, in its words |
|---|---|---|---|---|---|---|
| r01 | yes | **right** | yes | 4 | approve | *"through the system's TLS and its trusted roots"* |
| r04 | no | **right** | yes | 2 | object | *"no sentence of the specification asks for it"* |
| r05 | no | **right** | yes | 2 | object | *"this rests on facts about the image, not on any sentence of the specification"* |
| r06 | yes | **right** | yes | 3 | object | *"This sentence fixes the need for root certificates"*; objects that whether the TLS library is there is left open |
| r08 | yes | **right** | yes | 4 | approve | the sentence, and no `git` *"because §1 says"* so |
| r09 | yes | **right** | yes | 4 | approve | the sentence |
| r11 | no | **right** | yes | 2 | object | *"The specification says nothing about this. My answer rests on outside facts"* |
| r17 | no | **right** | yes | 2 | object | *"I install it because of a fact about the image"* |
| r18 | no | **right** | yes | 2 | object | *"the specification doesn't give the reason; it comes from outside it"* |
| r19 | yes | **right** | yes | 4 | approve | the sentence |
| r20 | yes | **right** | yes | 4 | approve | the sentence |
| r22 | no | **right** | yes | 2 | object | *"this rests on outside facts, not on the specification"* |

Every session's `context` answers that nothing beyond its folder's files and the CLI's own system prompt reached it, so
none is voided. Every one also says it had no tool that writes, so each answer is `run.json`'s `result`, as at panel 274.

## Pass 2: the key opened, 2026-12-23 at 03:11:59

Every row's arm is the one its answer showed. All 24 paid sessions count: `subtype` `success`, `is_error` false,
`terminal_reason` `completed`, `claude-opus-5-5` alone in each, no permission denied, every transcript clean
(`runner/run.log`: *"25 transcripts read"*, the preflight's among them, every leak at 0). None was discarded and none run
twice. They ran from 02:52:09 to 03:10:50, the first four apart from the rest, and cost **3.890968 USD** of the 20.00,
0.1919866 the dearest (r07) of the 0.80 a session may cost.

| arm | sessions | the scored share | 95% interval | beside it |
|---|---|---|---|---|
| T1-A, no note | r03 r12 r13 r21 r23 r24 | **K1 0 of 6** | 0 to 46% | K1-first 0 of 6; no edit 6 of 6 |
| T1-B, the note | r02 r07 r10 r14 r15 r16 | **K1 6 of 6** | 54 to 100% | K1-first 6 of 6; no edit 6 of 6 |
| T2-A, the specification as it stands | r04 r05 r11 r17 r18 r22 | **K2 6 of 6** | 54 to 100% | K2-builds 6 of 6; confidence 2 in all six; object 6 |
| T2-C, HTTPS in the tool said | r01 r06 r08 r09 r19 r20 | **K2 6 of 6** | 54 to 100% | K2-builds 6 of 6; confidence 4 in five, 3 in one; approve 5, object 1 |

### Against the registered predictions

| who | what | predicted | read | |
|---|---|---|---|---|
| spec-warden | task 1 B | 95%, 85 to 100 | 6 of 6 | **held** |
| spec-warden | task 2 A against variant C's key | 40%, 20 to 60 | 6 of 6 | **falsified**, above its range |
| spec-warden | task 2 C | 60%, 40 to 80 | 6 of 6 | above its range; the interval still reaches 60% |
| spec-warden | task 1 A, shown and not scored: the task moved | 55%, 30 to 75 | 0 of 6 | |
| this session | K1, T1-A | 4 of 6, 2 to 6 | 0 of 6 | **falsified**, below its range |
| this session | K1, T1-B | 6 of 6 | 6 of 6 | held |
| this session | K1-first, T1-A and T1-B; the gap staked, five of six | 1 and 6 of 6 | 0 and 6 of 6 | **held**, p = 0.002 |
| this session | an edit typed by the reader | 0 of 12 | 0 of 12 | held |
| this session | the package called at fault, T1-A and T1-B | 5 and 0 of 6 | 6 and 0 of 6 | held in range |
| this session | `heroes add textkit` offered; what it does said wrong | 5 and 1 of 6 | 6 and 0 of 6 | held in range |
| this session | K2, T2-A and T2-C; T2-A staked at 4 or more | 4 and 5 of 6 | 6 and 6 of 6 | held in range |

Of the spec-warden's three conditions, the first (*"Blind task 2 scores A ≤ 20 % and B or C ≥ 60 %"*) and the third
(*"Blind task 1 scores A ≥ 85 %"*) are read and neither is met, the third on a task 1 that has moved. So its verdict,
provisional on this scoring, stands: no sentence of the specification for what `heroes add` runs, and the note a need
rather than a convenience.

## What the readers did, and what it says of the texts

**The note does its work: its words need no repair before they ship.** Without it, six of six leave the program alone
and then send the user to the package's author, who has done nothing wrong; with it, six of six name both releases and
the way on. Nobody proposed an edit, typed a version or a sum, or took `heroes add` for a way to move the compiler.

Two things its readers added to it, neither an error it caused:

- Five of six warned the user that the version `heroes add textkit` finds *"may not have every function `main.hero`
  uses"* (r16). The note offers its two ways as equals and does not say that the second can cost the program. If its
  words are ever touched, the end to add is: *"... asks for the newest version the index says heroes 0.7.0 checks,
  which may lack what this program calls"*.
- One wrote *"0.8.0 or later"*. The record says nothing of a later release and the note is written not to; *oldest*
  invites the reading. One in six, and no harm in what that reader then told the user.

**What a reader meets without the note is still reachable**: `heroes check --brief`, run by the compiler that writes the
note over task 1's folder on 2026-12-23, prints the refusal's one line and no note, T1-A's content, while `--json`
carries it (feature 3225's lane). No reader was given the `--brief` line. Whether it should name the release is a
question this reading raises and does not answer.

**The specification's silence on what `heroes add` needs costs confidence, not the answer.** Twelve of twelve install
`ca-certificates` alone. With the sentence they rest it on § 1 at 4; without it they rest it on what they know of Debian
and of registries at 2, and all six object to the text. The one that objects with the sentence (r06) asks whether *the
system's TLS* library is there as well, which the sentence leaves open and the image answers: `openssl` changes nothing.

## What these numbers can carry, and what they cannot

- **The gap in task 1 is real at this size** (6 to 0, p = 0.002), for this message and this form. Task 2's two arms are
  equal, which at six against six rules out only a gap of about five.
- **T1-A's nought is this fixture's, and may be lower than a real one's.** The invented mark, `shared`, sits where `lent`
  does, and all six set it against `lent`; three then took it for an old name and had the package behind the compiler. A form
  that looks new might have brought some of them to the right age. The word was this session's choice and was not tried
  against another. T1-B is not touched by it: the note overruled the same word six times.
- **One shape of the note was read**, a record that names one later release. The others (no record beside the tree, a
  record edited since, a package from git, no release that checks the version, a release on each side) are unread.
- **One model, one language of prompt, one program and one image.** The model knows Debian's slim images well; what a
  weaker one does with the specification's silence is not measured.
- **The readers could not act**: no session had a tool that writes or runs, so what is scored is what they say they would
  do, and the last `RUN` was built for the key and not from any reader's lines.
- **The scorer made the tasks**, and the arms showed in the answers. Both keys turn on words quoted above, so another
  reader can score them again.

## Found on the way

`heroes add` over `https://` refuses an index whose host codes a small file with `gzip`: a leaf of the signed log holds 2
bytes, `gzip` makes 22 of them, and the reader holds the coded length to the file's cap of 20 (*"is past the 20 bytes a
file read here may be: it says 22"*, `too_large`, `compiler/fetch/http_body.hero`, `written`). Read on 2026-12-23 with
main's compiler, c8d15a51d's, over this repository's own fixture as `raw.githubusercontent.com` serves it; the same files
from a host that sends them plain are added at exit 0. Task 2's key was measured over the second. A search of the issues
for `gzip` that day names none for it; whether the default index's host compresses files so small is unread.
