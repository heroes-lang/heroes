# Panel 275, the blind reading's arms

Written by the coordinator on 2026-12-21 at 16:57 CET (`date`), after the folders were made at 16:56:25
and before any paid session started. `llm-ergonomist.md` left the arms to be decided once the seats had
reported; this file is that decision, and what it departs from.

## The arms

Four, twelve sessions an arm and a task, two tasks: 96 sessions. Each arm is the specification at
`be08d4de6` with one of the spec-warden's whole diffs applied, by `runner/tools/make_arm.sh`, which
takes a diff only where `git apply` and an exact applier agree byte for byte.

| arm | what a session reads as `spec.md` | sha256 of that file | the diff, its sha256 |
|---|---|---|---|
| S | the specification as it stands (`git show be08d4de6:spec/heroes-spec.md`, 526 lines) | `9b8e50ff70052c01e1600b359bbbd74ec57fb4bc573fa5529c46c08dba962239` | none |
| A | S with route A's text, 533 lines | `a306b5cd785cae61d263f027c623140ef740940a5e298968fdb64889d7f451e5` | `275-reports/spec-warden-A.diff`, `033e83bfc9a1aaad005a7b41ee16b437ee0f1ac913da34406962bbfcddd9eae9` |
| E | S with route E's text, which is E-live's, 526 lines | `703d0a54158228c80f7a0c6e9a706cdbc99811dbdcbe3533c76f24bd8fa6ad9a` | `275-reports/spec-warden-E.diff`, `7fb8da3a8b6e8cce1fec3eaac8be723c5b37e8dbb46d643c003825b394bd737d` |
| K | S with route K's text, 526 lines | `4cc1909057d5c02c1a570ae8f1e426bb793b48d2a3afc162add0f9b17f34cc4e` | `275-reports/spec-warden-K.diff`, `e81379b2095a8195e1a198651109dc1456e05d2c855e380bfd4949915518e6a1` |

The hashes are `runner/plan.txt`'s and each `runner/arms/<arm>.source`'s; the diffs' were read again with
`shasum -a 256` at 16:57. The seed of the shuffle is 2751; `runner/key.txt` holds which folder is which
arm, task and replicate, and no session's folder name carries any of the three.

## What this departs from, said once

1. **Three routes, where `llm-ergonomist.md` said two at most.** That limit was the price under the
   ceiling the brief asked, 20 USD. The author's answer of 2026-12-21, given to the question the brief
   put, was a yes with a ceiling of 50 USD. Three routes at check still divide the seats that have
   reported: A (the historian and the compiler-engineer approve, the ffi-pragmatist approves on five
   conditions, the spec-warden objects with no veto), E-live (the spec-warden would land it with W; the
   compiler-engineer, the ffi-pragmatist and the historian object, the ffi-pragmatist vetoing one clause
   of its text), and K (the floor the compiler-engineer, the ffi-pragmatist and the spec-warden each
   name as the conservative route). The spec-warden's predictions, registered at 09:38:15 before any
   build or price, give a rate for each of the three and for S. So each gets an arm, and the reading
   costs one arm more than the brief's largest design.
2. **The builder's report was not final when the arms were chosen.** `275-reports/build-affine.md` read
   56,283 bytes at 16:55, its census written and its last sections in progress. No arm depends on what
   it had still to write: A is the route feature 3332 names, and its arm is read whatever the census
   says of its price.
3. **Arm A's diff is the one of 10:38**, replaced by the spec-warden an hour after the predictions were
   registered, to carry the line of § 9 the ffi-pragmatist found. The predictions say of themselves that
   they were made from the coordinator's drafts made whole, no diff existing yet; arms E and K are the
   diffs of 09:54.
4. **E-scope has no arm.** Its text is arm E's; what differs is the judge, and the spec-warden
   registered a rate for each judge of that one text.

## What it may cost, and what stops it

`runner/run.sh`: `claude-opus-5-5`, a cap of 1.00 USD a session, one session at a time. It stops before
a session once the sum of every `total_cost_usd` has reached 45.00 USD, and before any session whose
cap would take the sum past 50.00 USD, the author's ceiling. At panel 274's mean, 7.599924 USD over 32
sessions (its `run.log`), 96 sessions are about 22.8 USD: an inference, unrun until this run ends.

## The preflight

`bash run.sh --preflight-only`, 2026-12-21 16:50:22 CET, `claude 2.1.352`: session
`c6c9f4ac-e46b-4313-a521-2c6a5ef23f6e`, a key the API refuses, cost 0, no file naming the session under
the system's temporary folders or `~/.claude`, and the scan's line `prompt-alone=yes git-status=reader,
no commit claude-md-or-memory=no prompts=ok names=0 cwd-path=seen`. `runner/preflight.result` holds it.

## Who judges each arm's programs

As the spec-warden's predictions name them: the trunk's compiler for S; the compiler-engineer's
prototype, in its E-live and its E-scope mode, for E, and in its K mode for K
(`.claude/worktrees/275-compiler-engineer`, `heroes-p3`); the builder's detector, A-move and A-strict,
for A (`.claude/worktrees/275-build-affine`). *Fell in* is read from the trunk compiler's run of the
program, whatever the arm.
