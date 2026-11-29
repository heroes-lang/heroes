# Panel 264, the spec-warden's report

Written 2026-11-28 from 18:53 (`date`), as the work went. Brief: `docs/panel/264-briefs/spec-warden.md`, read whole
with `00-shared.md` and `264-reports/critic-briefs.md`. The budget, by grep of design.md §1.6 at 18:54: **16384**
real tokens on `claude-opus-5` through `POST /v1/messages/count_tokens`, the payment rule unconditional; and the
author's amendment of 2026-11-22 (CLAUDE.md § Precedence): the most robust resolution wins over the budget and the
ceiling is raised to fit it, so a cost here is reported and never a veto on its own.

**My ground**: `.claude/worktrees/264-spec-warden` at `90682b99d` (its spec is `main`'s byte for byte: `git show
<rev>:spec/heroes-spec.md | shasum -a 256` prints `deca4f57...546b` for both), the seed's compiler built there
(`clang`, `real 22.94 user 19.51`, niced, the machine at load 44), scratch `.claude/worktrees/264-spec-warden-scratch/`.
The real instrument: `heroes measure spec/heroes-spec.md --refresh` in that tree with the trunk's `.env` sourced
(`${#ANTHROPIC_API_KEY}` printed 108), every draft applied to the tree's spec, counted, and reverted (`git checkout --
spec/heroes-spec.md`, `git status --short` empty after each). The control, `main`'s spec unchanged: **13,924 real**,
digest `5d1b3ec846bee12e`, the pin `main` carries (`measure-main.log`); vendored maximum **10,615** (cl100k; legacy
10,426), `main`'s `SPEC_TOKENS`.

## Q1. Which text 264 amends, and in which order the texts land

**264 amends panel 262's R1, never panel 257's sentence**, and R1 as it stands over `main`, which is not the text
lane-land262 holds.

- `main`'s § 13 (and `90682b99d`'s, the same bytes) holds panel 257's sentence *and*, since step 222a (`84617aafb`,
  2026-11-28 00:50), panel 263's amendment sentence (*"Where a signal handler of C's interrupted a `swapcontext` or
  `setcontext` before it loaded its target, ... may abort the program before it switches, saying so, where this
  runtime saw both."*), placed after the handler sentence and before *"No function of the program is a signal
  handler"* (ledger row 10615).
- lane-land262's working tree (HEAD `74907f15e`, 2026-11-27 18:24, an ancestor of `main`; `git merge-base
  --is-ancestor 84617aafb 74907f15e` false) predates 222a. So the brief's command, `diff <(git show
  main:spec/heroes-spec.md) .claude/worktrees/lane-land262/spec/heroes-spec.md`, shows two changes as one: R1
  replacing 257's sentence, and **263's sentence missing**, because the lane's base never had it.
- **215a does not merge over `main`**: `git merge-file` of `main`'s spec, the lane's base `74907f15e` and the lane's
  working text, in scratch copies, prints **1 conflict**, on line 438, the one physical line both changed. Step 215a
  has to be applied again by its anchor on `main`'s line, never merged or resolved by side.
- **R1 over `main`, built** (`scratch/apply.py`: 257's sentence, 346 characters, replaced by `spec-adopted.txt`,
  sha256 `20ae64da...6e6e`, the anchor asserted to match once): byte for byte lane-land262's text with 263's
  sentence kept where it stands, after R1's two sentences and before *"No function of the program"* (a Python
  comparison printed `True`). **This is the text 264 amends**, `scratch/r1-on-main.md`.
- **Its price, measured**: **14,214 real** (+290 over `main`'s 13,924), digest `279706e77dc6d2ce`; vendored maximum
  **10,818** (+203; legacy 10,629, +203). The lane measured +290 and +203 over its older base, so the delta holds,
  but **every pin step 215a carries is stale over `main`**: `REAL_TOKENS` 14,139, `SPEC_DIGEST` `4728108a04a1d015`,
  `SPEC_TOKENS` 10,766, and `LEDGER_ROWS` 148, which `main` already holds (its row 10615 is 222a's), so the landing
  pins 14,214, `279706e77dc6d2ce`, 10,818 and 149, its ledger row written against row 10615 and not row 10563.
- Two instruments read the sentence 215a moves, and they are unchanged by this: `tests/harness/spec_refusals.hero`
  (`SENTENCE_OPENS`, which 215a re-points at R1's opening) and `tests/harness/spec_switch_stop.hero` (263's sentence,
  which R1 does not touch). Whether the latter's anchor survives R1 is below (Q1, checked).

**The order** (both wait on lane bpp-land, as the brief says): **215a first, re-applied over `main` as above, then
the route's text, if any, as a diff of R1-on-`main`**. Reversed, the route's words would amend panel 257's sentence, the
text that is leaving (critic F2).

**Checked** (`git show main:tests/harness/spec_switch_stop.hero`): its anchor, *"Where a signal handler of C's
interrupted a `swapcontext` or `setcontext`"*, stands in R1 over `main`, since 263's sentence is kept.
`spec_refusals.hero`'s `SENTENCE_OPENS` takes 215a's value, R1's opening.

## Q2. Each route: does a word of R1 move, and the diff

Held to the compiler-engineer's runs (its report § 1 and § 2, this Mac, plain, 6 of 6 at `-O0` and `-O2`) and to one
run of my own (below). Every diff is against **R1 over `main`** (`scratch/r1-on-main.md`, sha256 `c1c920a8...2e24`;
`spec-215a-over-main.diff` beside this file builds it from `main`), checked to apply (`patch`, then `cmp` with the
draft). The drafts are `scratch/drafts.py`, every anchor asserted once.

**Three words of R1 are read two ways, and two of them move under every route, today's runtime included** (Q4 says
what each is): **W0a**, *"back into a call the signal interrupted, **not one a switch of C's had left**, unless"*; and
**W1**, the escape clause, *"unless this runtime cannot tell that the jump **landed there** (**on a coroutine's stack
`makecontext` was never given, or** a system whose C library it cannot read, say)"*. The third is R-d's own, **D**
(*"and C jumping back into its frames starts it again**, and where it does so by a save this runtime cannot see, the
program may abort when the handler returns, saying so**;"*), or **DN** for an R-d narrowed to a callback that ran
(*"may abort**, at its call or when the handler returns,** saying the handler was not seen to end, ..."*).

| route | words | diff beside this file | true on the runs? |
|---|---|---|---|
| **(b)**, the runtime unchanged | W0a + W1; no word of its own for 2919: its 2919 shapes run, inside R1's *may* | `spec-b.diff` | true on every plain run read (both tables), Q3 unread: a crash under (b) is neither a run nor an abort in words, so it would make R1 false whatever the words; so would an abort in ASan's words at `--sanitize`, which the critic's control met on a held shape (*"False positive error reports may follow"*, `critic-briefs.md` § 6), unread here for any route |
| **(a)** | the same words (`spec-a.diff` = `spec-b.diff`, `cmp`) | `spec-a.diff` | **false on `wd_0` and `wd_1`, whatever the words**: a watchdog across the door is R1's end, refused 6 of 6 in OFFSTACK's words; W1's object makes `un_1` a stated exception; **no word should absorb the door** (below) |
| **R-d**, as built | W0a + W1 + D | `spec-d.diff` | **R1 without D is false on 7 programs**: `as_0`, `as_1`, `as_2`, `as_4`, `as_5`, `as_7` (the function ran, **then** the abort, at the handler's return) and `as_6` (an abort where no function of the program ran while the handler was away); with D, true on every run read |
| **R-d with (a)** | the same as R-d (`spec-ad.diff` = `spec-d.diff`, `cmp`) | `spec-ad.diff` | false at the door, as (a) |
| R-d narrowed, **unbuilt**: an abort only where a callback ran while the handler had not ended, in words that keep *"not seen to end"* | W0a + W1 + DN | `spec-dn.diff`, `spec-adn.diff` | true on no run yet: the route does not exist |
| R1's own minimum, any route | W0a alone | `spec-w0a.diff` | leaves `un_0`'s escape unexampled |

**`as_6`, run twice**: my own *none* (`scratch/none/`: `held-2919/`'s header with shape 4, shape 0 whose coroutine calls
no function of the program before `as_restore`; held shape 0 as the control), built by my stage 2 (`sources
02bfc8a6246bf181`) against three runtimes, this Mac, `-O0`, 3 runs each, 20 s and 64 KiB bounds: the critic's probe
copied into my scratch fires **3 of 3** (no `answer ran` line, `none: -7`); **the compiler-engineer's R-d
(`compiler-engineer-d.diff` applied to my own copy) aborts 3 of 3, exit 134**, *"panic: a signal handler of C's
returned after this runtime had judged it left by a jump out of it ..."*; `90682b99d`'s runtime runs it 3 of 3, exit 0.
Its `as_6` reads the same (§ 1). Cause, read: `hero_sig_prune_to` drops an entry **at the jump the runtime sees**
(`sigentries.c:688`, `hero_sig_drop`), never at a later callback, so R-d's question at the return, *entry gone*, holds
whether or not anything of the program ran.

**Why no word repairs (a) at the door.** `wd_0`'s handler `siglongjmp`s from a callback back into C's loop, the
commonest handler there is (a time limit), and every reader of R1 calls that an end. W1's *"unless this runtime cannot
tell"* would be literally true of (a) there, because (a) does not read the door's record; that is exactly what makes it
the wrong repair: an exception defined by the runtime's own blind spot makes any limit true, and the example a reader
holds (*a coroutine's stack `makecontext` was never given*, *a system whose C library it cannot read*) predicts the run.
(a) is admissible on the text only once its `back_into` follows the door; until then it is refused by R1.

**Merging beats appending** (`.claude/rules/spec-shape.md`): every edit joins a clause already there; no sentence is
added.

## Q3. The price, on the real instrument

`heroes measure spec/heroes-spec.md --refresh` in my tree, each draft applied and reverted (`measure-<name>.log`),
`claude-opus-5`, 2026-11-28 18:55 to 19:22; vendored maximum (cl100k) beside it. Budget **16,384** (design.md §1.6);
`DELTA_GATE` 50 vendored per commit.

| text | real | over R1 on `main` | vendored max | over 10,818 |
|---|---|---|---|---|
| `main` (control, its pin) | 13,924 | | 10,615 | |
| R1 over `main` (215a) | **14,214** | (+290 over `main`) | 10,818 | (+203) |
| W0a alone | 14,225 | **+11** | 10,828 | +10 |
| **(b), (a)**: W0a + W1 | **14,245** | **+31** | 10,841 | +23 |
| **R-d, R-d with (a)**: W0a + W1 + D | **14,278** | **+64** | 10,866 | +48 |
| R-d narrowed: W0a + W1 + DN | 14,256 | +42 | 10,850 | +32 |
| my first W0 (retracted, Q4), alone / + W1 / + D / + W1 + D / + DN / + W1 + DN | 14,224 / 14,244 / 14,257 / 14,277 / 14,235 / 14,255 | +10 / +30 / +43 / +63 / +21 / +41 | 10,824 / 10,837 / 10,849 / 10,862 / 10,833 / 10,846 | |
| D alone on R1 | 14,247 | +33 | 10,843 | +25 |

Each piece by difference: **W1 +20 real, D +33, DN +11**. The largest text, 14,278, leaves 2,106 under the ceiling;
no raise. Each route's words as their own commit after 215a stay under `DELTA_GATE` (+23, +48, +32 vendored); 215a's
+203 is past it, as lane-land262's row already says. **The payment** (design.md §1.6, unconditional): no removal is
named that I would take. The one available is the may-list's example *"or a jump into a coroutine the signal did not
interrupt"*, which W0a makes derivable, but it is the example panel 262's blind rows for `h8`, `h12` and 2705 rested on
(D1 to D5 held with it), and its absence is unmeasured. So the words are paid by the registered predictions below
and by the author's rule of 2026-11-22 (CLAUDE.md § Precedence).

## Q4. Which words are true, and which a reader takes two ways

1. **"back into a call the signal interrupted"**: (i) a call whose frames lie on the line of calls the signal
   interrupted (panel 262's change 5: *"the call the signal interrupted is the one whose frames the jump lands in"*), or
   (ii) any call in progress on the thread when it arrived, the runner's `swapcontext` that started the coroutine
   included. **Live under every route**: today's golden
   `fixedbugs-2872-a-handler-on-a-coroutines-stack-that-saved-inside-itself-then-left-by-a-jump-is-refused` refuses a
   jump to the runner, true only on (i); so do (a)'s `ck` refusal and R-d's `as_1`, `as_2`, `as_4`. **No blind reader
   met it**: panel 262's thirteen programs hold no handler whose leave is a jump to the runner (`task-t1.md`,
   `task-t2.md`, `registration.md`, read). W0a settles it for (i). **My first wording, W0, *"on the stack it
   interrupted"*, I retract**: it brings in a word read two ways itself, since a reader knows one stack per thread and
   since route (b'') the runtime runs a callback on a stack of its own, so read literally it withdraws the end of
   `wd_0`. W0a excludes the runner's frames by what left them, and the door is no switch of C's.
2. **"may abort"**: the callback's abort, at its call, or the program's, anywhere after, on its account. **R-d's abort
   after the function ran is not what R1's *may abort* covers as written**, for three reasons: its subject is *"a
   callback called on that thread"*, and where § 13 means a later place it names it (panel 258's stop: *"at the jump
   ..., and else where the program next uses that code"*); the words it promises, *"not seen to end"* or *"from inside
   one"*, are not R-d's and cannot be, since R-d's handler is seen to return; and `as_6` aborts with no callback called
   while the handler was away, where R1 gives no abort at all. D says it; DN says it only of a narrowed R-d.
3. **The escape clause's example**: *"(on a system whose C library it cannot read, say)"*. `un_0` (a coroutine on a
   stack entered by the program's own assembly, the handler jumping back into the interrupted call) is refused in
   STANDING's words **by every route, today's included**, true only through *"cannot tell"*, and a reader on this Mac
   or Linux arm64 holds an example that predicts a run. W1 names that stack; its object, *"landed there"*, is what (a)
   asks (`un_1`). Whether a Boost.Context switch is the same shape is the ffi-pragmatist's run, unread here.
4. **Residues, unrun**: whether a reader takes a `longjmp`-built coroutine library's yield as *"a switch of C's"* (R1
   itself already sets *"switch"* beside *"jump"*); and R-d's words *"a save point this runtime cannot see"* would be
   false for a handler brought back by a jump the runtime follows and then returning through its wrapper, which pushes
   a new entry with a new serial. An inference from `hero_sig_reenter`, not a run: I found no such program in panel
   262's signal-stack-trick variants, whose coroutines never return through the wrapper.
5. **Instruments first** (`.claude/rules/spec-shape.md`): `spec_refusals.hero` reads `hero_signal_refuse`'s arms
   only, and R-d's words are a function of their own, `hero_signal_returned_refuse`, so D's *"saying so"* is held by
   nothing until the extractor reads it; (a)'s OFFSTACK is a tenth arm and moves the arm list at line 224 of that file
   (its words keep *"seen to end"*, so the `refusal-words` check holds them).

**Beside, not filed** (no GitHub write here): § 13's last paragraph has ended with no full stop since `70692545b`
(2026-11-13), *"... gives the count since its last call"*, the remedy macro copied with its own lack of one; no check
holds the two together (`grep` of the harness for the sentence).

## Registered predictions (their instrument: panel 262's blind runner, which exists; the run is the author's to authorise)

- **P1, W0a**: given R1 over `main` and the 2872 runner-jump refused golden's program, at least 4 of 5 readers with
  W0a answer that it may abort, and at most 3 of 5 without it.
- **P2, W1**: given `un_0`'s program, at least 4 of 5 readers with W1 answer that it may abort; at most 2 of 5 without.
- **P3, D against DN**: given `as_6`, at least 4 of 5 readers of D answer that it may abort, and at least 4 of 5 readers
  of DN that it runs.

## Verdict (the seat's form)

- `verdict`: **object** to (a) as built and to R-d as built; **approve** (b)'s words, W0a + W1, conditional on Q3; no
  veto (counts measured, not provisional).
- `section`: design.md §1.6 (budget held: 14,278 at most), §1.2, §1.12 (rank 3, which decides between routes only on
  Q3's run).
- `spec_token_delta`: 13,924 → 14,214 (215a, +290 real, +203 vendored); then +31 real (b, a), +64 (R-d, R-d with a),
  +42 (R-d narrowed), each on 14,214.
- `removal`: nothing, and that is a problem; the one candidate is named in Q3 and not taken, for want of a measurement.
- `needed_for_self_hosting`: no.
- `argument`: R1 is true under (b) on every run read, once two words a reader takes two ways are fixed, and those two
  are owed under every route. (a) as built falsifies R1's end on the commonest handler, a watchdog across the door, and
  no word may absorb that. R-d as built aborts after the function ran and aborts `as_6`, where no Heroes function ran
  at all: R1 says neither, and saying the second (D, +33 real) tells every reader that a correct C pattern may abort.
  An R-d narrowed to a callback that ran costs +11 and refuses nothing harmless, but is unbuilt.
- `prediction`: P1 to P3 above.
- `condition`: Q3 showing (b) crash or corrupt moves me to the most robust route that run admits; (a) following the
  door's record lifts the objection to (a); R-d narrowed and run on the family lifts it to R-d, with DN.

## What I ran, and what I did not

Ran: the reads named above; the trial merge (`git merge-file`); R1 over `main`, built and checked; 15 counts on
`claude-opus-5` (the control, R1, thirteen drafts) and the vendored count of each; the seed's compiler and stage 2 in my
tree; *none* against the probe, R-d and `90682b99d`'s runtime, `-O0`, this Mac, 3 runs each. **Not run**: *none* at
`-O2`, under `--sanitize`, or in Linux arm64; Q3; any Boost.Context program; DN's runtime, which does not exist; the
blind reading (a paid run, not authorised); the followed-jump-back shape of Q4 item 4.

**Left for the synthesis** (19:26): `.claude/worktrees/264-spec-warden` at `90682b99d`, clean, its builds removed (a
re-price needs only the seed's compiler, 23 s, and `.env` sourced); `264-spec-warden-scratch/` (976 KiB: the drafts,
`drafts.py`, `r1-on-main.md`, every `measure-*.log`, *none*'s sources and outputs); no container. **What waits on the
compiler-engineer**: Q3 (whether (b) crashes or corrupts) and the `--sanitize` columns, which decide whether (b)'s
words are true; the family under each route; Linux arm64. Ended 19:26 (`date`).
