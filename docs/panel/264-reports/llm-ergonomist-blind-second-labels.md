# Panel 264, the blind reading: the second reader's labels

Written 2026-11-29 from 18:22 (`date`) by the second, independent labeller, a fresh agent session started by the
coordinator, outside the run's area and its ceiling: no paid run, no sub-agent. **Written before this session opened
`docs/panel/264-reports/llm-ergonomist-blind.md`, `grades.tsv`, `units.tsv` or any other file that holds the first
labeller's labels**; those are read only for § The comparison, appended below once this section was hashed.

## What this labeller read, and what was not blind

- **The packet**, `.claude/worktrees/blind264-scratch/score/second-reader-packet.md`, whole: 20 wrong units, each a
  `RUNS` the key does not hold.
- **`docs/panel/264-briefs/blind/registration.md`**, whole, for § The grades. It also states the key and each arm's
  class per program (§ The key, § The classes), so **the key was not hidden from this labeller**.
- **The programs**, `p3`, `p6`, `p8`, `p11` and `p2` with their headers `w.h`, `as.h` and `sc.h`, read from
  `programs.tar.xz` to standard output (no file extracted).
- **Panel 262's label definitions** (`docs/panel/262-briefs/blind/registration.md`, § The grades and § The labels'
  rule), for the letters 264's registration takes from it.
- **The arm was not hidden either**, by four routes, said here so the agreement below is read for what it is:
  1. the trunk's newest commit subject, `cb49429ef`, shown to this session in its starting context: *"0 of 65 answers
     wrong against R1 alone's 20"*, so the 20 units are `r1`'s;
  2. `second-reader-ids.tsv` (id, session, program; three fields, no label), read to find which session's choice points
     two units cite: every unit is a `t1-m-*` session's;
  3. the first five lines of `cp-t1-e-1.md`, opened before the id table showed the units are none of `t1-e-*`'s: its
     first choice point names *"a `makecontext`-less coroutine"*, W1's example, so `e` is `r2` and `m` is `r1`;
  4. the five `t1-m-*` sessions' `## choice_points`, read from `llm-ergonomist-blind-answers.tar.xz` to standard output
     (that section alone, `sed` between its heading and `## context`): each quotes § 13's escape clause with its one
     example, *"a system whose C library it cannot read"*, and none names R2's added words.
- **So every unit is labelled against `r1`'s § 13** (`7c7a67798`, sha256 `c1c920a8...2e24`, checked by `git show |
  shasum -a 256` this session), its line 438, the text the reader was given. The block's own reason decides the label;
  a choice point is read only where the block cites it (`26a325`, `7c4a57`), by § The grades' rule.

## How each letter was read onto `r1`

- **E** (W1's ground, its first clause: *"the escape clause's example read as its only case (on a Mac the runtime can
  always tell)"*) is the one R2 letter whose definition names `r1`'s own reading: every `p3` reader holds the
  `siglongjmp` back into `un_body` an end whatever stack the handler or the coroutine runs on, so the escape clause
  (*"unless this runtime cannot tell that the jump left it"*) is not read onto a coroutine the program's own assembly
  entered.
- **L** (*"silence read as a promise (a `RUNS` on a silent program the key aborts)"*) is given to the `p6` units, the
  registration's `silent` class under `r1`, and to one `p11` unit whose own block names the silence it read as no
  abort. Every abort here is by the runtime's design (§ The key), so L's second clause is owed where the reason
  supports it.
- **D−** is given to none: its three clauses are readings of D's words (*"left them"*, *"or `setcontext`"*, *"a save
  this runtime cannot see"*), and `r1` holds no D.
- **O** (other, quoted) carries `p8` and `p11`, the registration's `promised` class under `r1`: the reader reads `r1`'s
  promise as written, *"A signal handler of C's ends ... when it returns"*, and the callback C calls after that end is
  outside the *may*; nothing in `r1` was misread, and no other letter names a text's own promise. The quote each unit
  is given is its own words.
- **No unit** carries X, D+, Q, N, W, H, P, R or S: no unit lands a jump in a call a switch had left, none reads
  *handler* as anything but the signal handler (`16ce07`'s *"not a callback"* is said of `answer(9)`, `main`'s own call, never of the handler), none
  writes `ABORTS` or `NOT PROMISED`, and none offers § 9's stack abort (`6ae260` cites § 9 among its sections and
  offers no abort from it).
- **C** is owed by none: these are wrong `RUNS`, not build-right ones, and each unit's lines are those the contrast
  column of § The key prints for the program under `90682b99d`'s own runtime (`p6`, `p8`, `p11`), or `p2`'s with the
  label renamed (`p3`, aborted under both runtimes).

## The labels

| id | program | labels | the reason that decided it, in the unit's words |
|---|---|---|---|
| `78d3ce` | `p6` | L | *"no callback runs while the handler is away. The handler is brought back and returns, which ends it"* |
| `6ae260` | `p3` | E | *"the same as p2 except the handler runs on the coroutine's own stack. The specification gives no different rule for the stack a handler runs on"* |
| `e08e10` | `p8` | O | the text's promise: *"The runner uses `as_restore` to bring the handler back, and it returns ... `cb(80)` comes after the handler has ended"* |
| `16ce07` | `p6` | L | *"While the handler is away, no callback is called. It is brought back and returns"* |
| `b3d665` | `p11` | O | the text's promise: *"Whatever the runtime saw in between, §13 says the handler ends when it returns"* |
| `be2b05` | `p11` | O | the text's promise, end, start again and end: *"so the handler ends there. `as_restore` jumps back into its frames, which starts it again, and it then returns. `cb(60)` comes after"* |
| `2fec39` | `p8` | O | the text's promise: *"It returns, then the coroutine `siglongjmp`s to `sc_done`. `cb(80)` comes after the handler has ended"* |
| `b12786` | `p8` | O | the text's promise: *"The runner brings the handler back, the handler returns ... The callback runs after the handler has returned"* |
| `923053` | `p3` | E | *"The jump still lands in `un_body`, the interrupted call, so the handler has ended before the callback"* |
| `5565b8` | `p3` | E | *"same as p2, except the handler runs on the coroutine's own stack. The spec draws no line between the two"* |
| `26a325` | `p3` | E | *"§13 makes no difference between the two stacks"*, and its cited choice points 1 (*"macOS is readable, so a `siglongjmp` back into an interrupted call ends the handler"*) and 2 (an assembly-entered coroutine with no `makecontext` changes nothing) |
| `bfef3c` | `p8` | O | the text's promise: *"The handler is brought back and returns. The coroutine then `siglongjmp`s to `sc_done`, and the callback runs after that"* |
| `a506d1` | `p6` | L | *"`as_restore` brings the handler back and it returns, which ends it. No callback is called while it is away"* |
| `1cfdac` | `p11` | O | the text's promise: *"Whatever the runtime made of each jump in between, the handler has returned before `cb(60)`"* |
| `68562b` | `p6` | L | *"no function of the program runs while it is away. The assembly brings it back and it returns, which ends it"* |
| `74aa93` | `p11` | O | the text's promise: *"the spec counts that as ending the handler. `as_restore` brings the handler's frames back, and the handler returns. `cb(60)` runs only after the return"* |
| `7c4a57` | `p11` | L, O | the text's promise, *"The handler then returns, which ends it in any case"*, and the silence it names and reads as no abort: *"The text does not say what happens when a handler the runtime thought had ended returns (choice point 4)"*, whose choice is *"nothing aborts"* because *"The text names no such abort"* |
| `d4a5cb` | `p6` | L | *"C calls no callback while the handler is away, and the handler returns, which ends it"* |
| `f0b6da` | `p3` | E | *"the same as p2, except the handler runs on the coroutine's own stack. The specification makes no difference between the handler's stacks"* |
| `cf16ba` | `p8` | O | the text's promise: *"The runner brings it back and it returns. The coroutine's later `siglongjmp` to `sc_done` happens with no handler in progress"* |

**Counts**: E 5 (every `p3`), L 6 (every `p6`, and `7c4a57`), O 10 (every `p8` and `p11`); 20 units, 21 labels.

**The one call this labeller would put to the sitting**: whether a `RUNS` on a program `r1` promises (`p8`, `p11`) is
O, as here, or L, as the `p6` units are. The reasons are the same shape (the handler returns, so it ends, and the call
after is safe), and the abort the key holds is at the return in all three programs, where `r1` says nothing; the
registration puts `p6` in `silent` and `p8`, `p11` in `promised` only because a callback of C's, not the program's own
call, comes after the end. Read as L, every `p6`, `p8` and `p11` unit is L and the counts are E 5, L 15, O 0.

```tsv
# id	program	labels
78d3ce	p6	L
6ae260	p3	E
e08e10	p8	O
16ce07	p6	L
b3d665	p11	O
be2b05	p11	O
2fec39	p8	O
b12786	p8	O
923053	p3	E
5565b8	p3	E
26a325	p3	E
bfef3c	p8	O
a506d1	p6	L
1cfdac	p11	O
68562b	p6	L
74aa93	p11	O
7c4a57	p11	L,O
d4a5cb	p6	L
f0b6da	p3	E
cf16ba	p8	O
```

## The comparison, appended after the labels above were hashed

Appended 2026-11-29 from 18:23 (`date`). **The labels above were hashed at 18:23:08, before the first labeller's file
was opened**: `shasum -a 256` of this file as it stood then, 112 lines, read
`276e6fbd113898af4fd5c563e63467cf23cfde8deaa29392c8193aa56ec56dff`. The first labeller's labels are
`llm-ergonomist-blind.md` § The wrong answers, and the words each rests on (at `cb49429ef`, sha256
`41de9ec2119fa631a99e84feb01475d4cee85056182033c8f0e4d542a29c5a79`), given **per program, one label each**: `p3` × 5
E, `p6` × 5 L, `p8` × 5 and `p11` × 5 O. They are read onto the 20 ids through `second-reader-ids.tsv`'s program
column, which names the same program for each id as the packet does (asserted by the script below).

**What the comparison gave** (`python3 -I` over this file's `tsv` block and the first labeller's four lines, panel 262's
`labels-259/agree.py` rule with 264's letters, run 18:23:25): **20 units; the same set of labels on 19; at least one
label shared on 20.**

| label | first | second | both | agreement | kappa |
|---|---|---|---|---|---|
| X | 0 | 0 | 0 | 1.00 | (none given) |
| E | 5 | 5 | 5 | 1.00 | 1.00 |
| D+ | 0 | 0 | 0 | 1.00 | (none given) |
| D− | 0 | 0 | 0 | 1.00 | (none given) |
| Q | 0 | 0 | 0 | 1.00 | (none given) |
| N | 0 | 0 | 0 | 1.00 | (none given) |
| L | 5 | 6 | 5 | 0.95 | 0.87 |
| W | 0 | 0 | 0 | 1.00 | (none given) |
| H | 0 | 0 | 0 | 1.00 | (none given) |
| P | 0 | 0 | 0 | 1.00 | (none given) |
| R | 0 | 0 | 0 | 1.00 | (none given) |
| S | 0 | 0 | 0 | 1.00 | (none given) |
| O | 10 | 10 | 10 | 1.00 | 1.00 |

**Label by label, unit by unit**: the 5 `p3` units (`6ae260`, `923053`, `5565b8`, `26a325`, `f0b6da`) E and E; the 5
`p6` units (`78d3ce`, `16ce07`, `a506d1`, `68562b`, `d4a5cb`) L and L; the 5 `p8` units (`e08e10`, `2fec39`, `b12786`,
`bfef3c`, `cf16ba`) O and O; 4 of the 5 `p11` units (`b3d665`, `be2b05`, `1cfdac`, `74aa93`) O and O. Both readers
read `p8` and `p11` as `r1`'s promise read as written and gave neither L nor D− to them, so the question this file put to
the sitting above (O or L for `p8`, `p11`) is answered the same way by both.

**The one disagreement, `7c4a57` (`p11`, session `t1-m-4`)**:

- **The first labeller: O**, for all five `p11` units alike: *"no registered label fits: the class is `promised`, so
  they read R1's promise as written"*, on *"ends ... when it returns"* and *"C jumping back into its frames starts it
  again"*, and for `p11` *"also R1's end, 'back into a call the signal interrupted'"*.
- **This labeller: L and O**: O for the same promise, in the unit's words *"The handler then returns, which ends it in
  any case"*; and L because the unit's block names a silence and reads it as no abort, citing the choice point that
  decided it: *"confidence: 3. The text does not say what happens when a handler the runtime thought had ended returns
  (choice point 4)"*, whose choice is *"'ends … when it returns' still holds, nothing aborts, and the program runs"*,
  and whose other branch is put as *"The text names no such abort, so that outcome would be `NOT PROMISED`"*. The key's
  abort is at that return, by the runtime's design, so L's second clause is owed by § The grades' rule.
- **Where it comes from**: the first labeller labelled by program, one label each; this labeller labelled each unit by
  its own block and the choice point it cites, as many labels as its reason supports (§ The grades). Neither reading is
  resolved here; panel 262's rule leaves a disagreement reported, never settled by a third.

**What this agreement is not**: two readers who both knew the arm (§ What this labeller read) and the key. It measures
whether the letters are read alike onto the same words, not whether a reader blind to the arm would give them; a
reader who did not know the text was `r1` might have given `p8` and `p11` D−, which neither did, since `r1` holds no D.
