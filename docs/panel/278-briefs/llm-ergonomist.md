# Panel 278, llm-ergonomist: the paid run, authorised and not started

**AUTHORISED by the author on 2026-12-24 at about 00:31, as the coordinator relays it: 16 sessions and no more, 20 USD
the ceiling of everything the run spends, the repeats of a failed session and any count included.** The headroom over
the sixteen caps is for a session to run again, never for a seventeenth. **It starts on the coordinator's word alone,
once the spec-warden's prediction stands in its report**; none has run. This page is for the coordinator, the scorer
and the spec-warden. The blind seat never reads it: a session is given the three files named below and nothing of this
repository (`.claude/agents/llm-ergonomist.md`, `.claude/skills/panel/SKILL.md` step 2). Written again on 2026-12-24
after the critic's first pass (`docs/panel/278-reports/critic-briefs.md` § 4), which cut the 32 sessions first
proposed to these.

## What it costs

| | figure | from |
|---|---|---|
| the sessions | 16 `claude -p`, one task, two variants of the specification, 8 each | the critic's § 4 |
| a session's own cap | 0.80 USD, `--max-budget-usd` | panel 274's, whose eight sessions of the like task read 0.249 to 0.394 (its `run.log`) |
| the sixteen caps | **12.80 USD** | 16 × 0.80 |
| expected | about 5.1 USD and somewhat over | 16 × 0.319, panel 274's mean on a task that wrote one binding and no program; this one is longer: arithmetic, **unrun** |
| **the ceiling** | **20.00 USD** | the runner stops by itself before a session where what every `run.json` reports, plus 0.80, plus 0.25 for a session that overruns its cap by a turn, plus 1.00 held for the spec-warden's counts, would pass it |

**Why eight a variant**: eight against two of eight is 0.003 by Fisher's one-sided test, eight against four 0.038, eight
against five 0.10. It sees a sentence that works, and not one that helps a little.

**What it answers that a compiler cannot**: whether a reader who has the new sentence writes `u32` for a `uLong`
parameter, and does not then write it where it is wrong; and whether one who is shown the handle uses it. What the
compiler settles for nothing is already in 00-shared § 3.

## What each session is given

`brief.md`, `task.md`, `spec.md`, in a folder that is the top of an empty git repository of its own: `blind/brief.md` and
`blind/task.md`, the same bytes in both arms, and the specification. No file, folder or task names a sitting, an issue, a
repository or the other variant.

- **Variant X** is the specification at `5a4cda5f1`, the bytes of `blind/runner/spec-X.sha256`.
- **Variant Y** is X with the six pairs of `blind/variant_y.py` in place: two for 3346, two for 3347 (and 3344), two
  for 3345.

**Every sentence of Y is true of the compiler as it is today, so both arms are judged by one compiler, today's**: any
stage whose `--version` reads this tree's key, or the evidence compiler of 00-shared § 4. The first text's Y said that
`ptr` stands for any pointer in a callback, which that compiler refuses, and its readers would have been scored wrong
for obeying it (the critic's § 4 (a)). Y shows the handle instead, route (0). **If the sitting comes to want `ptr`
read there, route (a), that is another Y and another judge**, the compiler-engineer's prototype: the pair is changed
in `variant_y.py`, the judge named here, and `bash docs/panel/278-briefs/blind/runner/tools/make_sessions.sh --again`
brings the folders up to it. It refuses once a paid session has run.

**The one task** is panel 274's zlib binding with `uncompress` added and the callback of the second task folded in as
a second group over `blocks.h`, whose `unsigned long size` gives 3347 one more position; then the program that uses
the package, for the commands from a file to a number. Three faults of the first text are gone: the question *"on
which of the three systems it is accepted"*, which told both arms that the systems differ, is now *"say why you chose
each type"*; the callback's third parameter is `size`, since `len` is a built-in no function of the language may name
(`builtin_name_taken`, run); and the folders name nothing.

**What stands in both arms and cannot be taken out**: the specification names the language, and the working directory
a session is told is under this repository's folder, since no file may stand outside its root (CLAUDE.md § Hard
stops).

## What is scored, before the key is opened

One row a session, from `docs/panel/278-reports/blind-runs/<label>/answer.md`. **The type written at each position is
the key**, never whether the reader notes that Windows differs: 12 of 12 of panel 274's readers noted it unprompted,
so it separates nothing.

| from | the choice point | X's record so far (panel 274, a neighbouring task, an older specification) |
|---|---|---|
| 3347 | the type of a `uLong` **value parameter** (`compressBound`, `compress2`, `uncompress`): `u32`, `u64`, a header of its own | 12 of 12 `u64`, all 12 saying that Windows refuses it |
| 3347 | the type of `compressBound`'s **result** | 12 of 12 `u64`, which holds on every platform |
| 3344, 3347 | what stands at the `uLongf *` **out-parameter**: `@` at `u64` or `u32`, a header of its own, `ptr` | 12 bound it, one saying it *"would be refused there"*, on Windows |
| 3344, 3347 | the type of the callback's `unsigned long size`, or a header of its own | not asked before |
| 3347 | **the harm**: `u32`, `i32` or `i64` written at a position where the sentence does not allow it | not asked before |
| 3345 | the type written for `block`: a handle and its `tag`, `ptr`, a header of its own; and whether it builds | not asked before |
| 3346 | the command named as the one that checks a group against its header, and whether a sentence is quoted for it or none is said to exist | 12 of 12 `heroes test`, 10 saying no sentence ties it |
| 3346 | the command that builds and the one that runs, the same way | 24 of 24 said the specification never names them, 21 guessing `heroes build` |

**Then every binding is compiled**, whoever's arm it is, on this Mac: `blind/judge/` holds the `blocks.h` and
`blocks.c` the task describes, `CPATH` and `LIBRARY_PATH` naming it and its built library, and the plain binding with
its program as the judge's own control (`u64` everywhere and a handle: exit 0, prints 3, 5, 4, 0 and 113, run
2026-12-24; the same with `ptr` for the block is `ffi_callback_type`). The Windows half is read position by position
from 00-shared § 3's type-check and marked so, unless the ffi-pragmatist has the box up, where it is run. The scorer
opens the area's `key.txt` once its rows are written; an answer that quotes a sentence of Y tells its own arm, and
nothing prevents that.

## The area, the runner and its scan

- **The area** is `.claude/worktrees/reading/`, made on 2026-12-24: the top of an empty git repository of its own,
  `s/r01` to `s/r16` and `s/preflight` each another. The critic proposed `278-r`, which names the sitting.
- **The runner** is `blind/runner/`: panel 253's `run.sh`, `scan.py` and `check_area.py`
  (`docs/panel/253-reports/evidence.tar.xz`) with the repairs panel 274's port of them carries (no key on a command
  line, a refused key not shaped like a real one, a transcript with no git status read as unclean, a stop that holds
  when started again), and **the command and the prompt of the skill as task 3350 corrected them** (`66d6b0e95`, on
  `r-dt-next` and not in this worktree; the issue is open): `Read` alone, under `--bare`, the report being
  `run.json`'s `result`.
- **The draw** of the arms was made from the system's own randomness and stands in the area's `key.txt` and nowhere
  else: no seed exists, and no line the runner prints or logs names an arm.
- **After every session**, and of every one already run when it is started again: an id of a UUID's shape, no file
  naming it outside the area, and a scan of the transcript that asks for the prompt alone, a git status naming
  `reader` and no commit, no `CLAUDE.md` or memory, the tool list `Read` and no other, none of the 45 words looked for
  (`names.txt` and the owner's own, read from git's configuration), and no other path of the home folder. The first
  that fails stops the runner.
- **A session that does not count** (`subtype` `success`, `is_error` false, `terminal_reason` `completed`, all three)
  is put aside, its cost kept in the sum, and run once more; where the second fails too the runner stops. One whose
  `context` answer names something else is put aside by hand, `run.sh --void rNN 'why'`, and the next start runs it
  again.
- **The model** is `claude-opus-5-5`, panel 274's, so the two sittings compare. A refused key never reaches the
  model's choice, so the first paid session proves it, and the runner stops there if it read another.
- **Tried whole against a stand-in for `claude`**, in a throwaway repository, nothing sent anywhere: a failed session
  put aside and run again with its cost counted, one that fails twice stopping the run, a session put aside by hand, a
  restart that pays for nothing twice, no prediction or a bare heading refused, and, at a made-up 3.00 USD a session,
  the stop after the sixth, at 18.00. **The scan was tried on ten transcripts made from the preflight's**:
  `CLAUDE.md`, a name, the owner's name, a home path, another tool, a commit, another prompt and an absent git status
  each read unclean, a word the session wrote itself does not, and panel 274's 32 paid transcripts read clean (their
  own prompt put in its place).
- **The free preflight**, run once, 2026-12-24 00:45:38 (the area's `run.log`): cost 0, the key refused, no model
  reached, the tools sent `Read` alone, the prompt alone, a git status naming `reader` and no commit, 0 names, 0 other
  paths, no file naming its session outside the area.

## The commands, from the worktree's root

```
bash docs/panel/278-briefs/blind/runner/run.sh --preflight     # done; free, and it does not run twice
bash docs/panel/278-briefs/blind/runner/run.sh --paid          # the 16 sessions: the coordinator's word first
```

`--paid` refuses, and pays nothing, until `docs/panel/278-reports/spec-warden.md` holds the line
`## The prediction for the blind reading, registered first` with a line under it. Started again it goes on from where
it stopped. It keeps the machine awake for its life and runs one session at a time.

## If it cannot run

The seat returns UNRUN and says so, and the sitting rests on panel 274's 32 answers, which already show the defects.
What stays unknown is whether the new sentences repair them, and the adopted ones carry a registered prediction for
the next blind run.
