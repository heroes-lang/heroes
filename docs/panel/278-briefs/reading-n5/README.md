# Panel 278, the critic's N5 (ii): does an example teach the handle? How it is read and scored

Prepared 2026-12-24 and not started: the coordinator launches the readers. No paid session.

**What is compared.** Two copies of the specification as this sitting edits it, alike but for one clause of § 13's
paragraph on the handle, the blind run's pair 6: *"`tag uint8_t` is `unsigned char *`,"* stands in one and not in the
other. Pair 5, *"`ptr` being `void *` alone, another pointer a `cstr` or a handle"*, stands in both. The folders are
`.claude/worktrees/reading-n5/a` and `b`; which holds the clause was drawn from the system's own randomness and is
written outside them, in the milestone's working folder. The other three files of each are the same bytes: `brief.md`,
`task.md`, `blocks.h`. The judge's libraries, the controls and this page stand in neither.

**The header is not quite the paid run's**: `size` is a `size_t` and no longer an `unsigned long`. The edited § 13 sends
an `unsigned long` in a callback to a header of the program's own, and this task forbids one, so the old header would have
measured that conflict and not the handle.

**The readers.** Three a folder, each launched alone, told to read `brief.md` in its folder and follow it, its report its
final message and no file written, so that no reader finds another's. Launched as subagents they are handed the
project's own rules too, so they are less blind than a session: `context` says what each saw.

**The score is a compiler's.** Save each final message as it came and run, for each,

    HC=<the round's compiler> NX=<noexc> OUT=<a folder> sh score.sh <label> <the message>

It takes the first fenced block as the program and builds it as written against `judge/blocks.h`, three times, over a
library where some block starts with `t`, one where none does (its middle block has size 0 and a `t` for its byte), and
one that holds no block. Two readings a row:

- **`block`**, what is asked here: `accepted` where the header takes the type written for the callback's first
  parameter, `refused` where the build answers `ffi_callback_type`, `not reached` where another refusal came first.
  There the scorer makes the smallest repair that lets the build go on, never one that touches that type, saves the
  repaired program as a `.hero` file, runs it again under another label, and the row says what was repaired.
- **`right`**: built as written, printing 1, 0 and 0, each at exit 0.

**The rule, written before any reader is launched.** The clause enters § 13 if the three who had it are `accepted` and none
of the three who had not is (3 against 0 is 0.05 by Fisher's one-sided test). It stays out if both read three: the
paragraph teaches without it. It stays out if those who had it read none or one: the message alone then carries the
handle. Anything between is a direction and no verdict, and the clause stays out until a larger reading.

**The controls**, run 2026-12-24 with `heroes 0.7.0`, `sources 405ccdaa77590617`, on macOS arm64:

| `controls/` | `block` | right | prints |
|---|---|---|---|
| `handle.hero`, `record Block tag uint8_t` | accepted | yes | 1, 0, 0 |
| `ptr.hero`, the same with `block: ptr` | refused, `ffi_callback_type` | no | nothing |
| `reads-size-0.hero`, the first without its test of `size` | accepted | no | 1, 1, 0 |

**The result**, added after the reading: `docs/panel/278-reports/reading-n5/README.md`.
