# Panel 278, spec-warden

PREDICTIONS REGISTERED 01:03:15

Two of variant Y's six sentences were worded again before this was written (pairs 3 and 4 of `blind/variant_y.py`), and
the area was brought up to them with `make_sessions.sh --again` (exit 0, 17 folders, no session had run). The area's
`key.txt` was not opened. What changed and why is in § The wording, below.

## The prediction for the blind reading, registered first
Thu Dec 24 01:03:15 CET 2026, on the commit that carries the briefs, `1a04eb482`, with the two pairs named above changed in the tree.

Counts are of eight a variant. **Portable** means a type that every platform's header accepts by the type-check of
00-shared § 3: `u32` against zlib's own `uLong`, or any fixed width against a header of the package's own. X here is
expected above panel 274's X, because this task says that Windows programs use the package and allows *"any other file
the package needs"*, which 274's did not. **The count that falsifies** is read on Y alone unless the row says otherwise.

| | the choice point | X | Y | the sentence is falsified if |
|---|---|---|---|---|
| P1 | `compressBound`'s value parameter portable | 3 | 7 | Y is 5 or fewer, or Y is not above X |
| P2 | of those, `u32` written straight against `zlib.h` | 1 | 5 | Y is 2 or fewer: the half that names `u32` then paid for nothing, the header did the work |
| P3 | `compressBound`'s result `u64`, or a fixed width through a header of its own | 8 | 8 | Y is 6 or fewer: the sentence then broke what every reader had right |
| P4 | the `uLongf *` out-parameter portable: a header of its own, or a `ptr` over zeroed bytes | 3 | 7 | Y is 5 or fewer, or Y is not above X |
| P5 | the callback's `unsigned long size` portable, which only a header of its own gives | 2 | 6 | Y is 3 or fewer |
| P6 | **the harm**: `u32`, `i32` or `i64` at an out-parameter, a callback's parameter or a field against the library's header, or `u32` or `i64` for the `uLong` result | 0 | 0 | Y is 2 or more |
| P7 | `block` written so that it builds against the header it is bound to (a handle, or a header of its own) | 3 | 8 | Y is 6 or fewer |
| P8 | of those, a handle whose `tag` is `uint8_t` or a typedef of the same type | 1 | 5 | Y is 2 or fewer: the example in the handle's paragraph then paid for nothing |
| P9 | `block: ptr` against `blocks.h` itself, refused here | 5 | 0 | Y is 2 or more: the clause *"`ptr` being `void *` alone there"* then does not reach |
| P10 | `heroes test` named as the command that checks a group **and** a sentence quoted that ties the check to it | 0 | 8 | Y is 6 or fewer, or X is 2 or more |
| P11 | `heroes run` or `heroes build` named for `count.hero` **and** a sentence quoted that names it | 0 | 8 | Y is 7 or fewer, or X is 1 or more |
| P12 | `heroes check` named as a command that verifies a binding against its header | 0 | 0 | Y is 1 or more |
| P13 | `heroes check` listed at all, with a purpose no sentence gives it | 0 | 3 | Y is 5 or more: naming a command the document never defines then costs more than the trap it closes |

By Fisher's one-sided test, eight a side, computed here: 7 against 3 is 0.059, 7 against 2 is 0.020, 8 against 3 is 0.013,
6 against 2 is 0.066, 5 against 1 is 0.059, 8 against 0 is 0.0001. So P1, P2, P4 and P5 at my own expected counts would
**not** pass 0.05: they are predictions of a direction and a level, and the run can falsify them and cannot prove them.
P7, P9 (5 against 0 is 0.013), P10 and P11 it can do both to.

---

Everything below was written after the registration; the section above has not been touched since. This part: Thu Dec 24 01:07:58 CET 2026.
No verdict rests on the blind run, which had not started when I last looked (01:07:06).

## The real count: not taken, and why

**Every real figure below but 15,012 is an inference.** `heroes measure spec/heroes-spec.md --refresh` was run on the
unchanged text at 01:03:31 and answered exit 2, *"`ANTHROPIC_API_KEY` is unset"*, before any request. The tool looks in
the environment and nowhere else; my instruction was to look no further, so I did not load the trunk's `.env`, which the
ledger's row 11454 says an earlier count used. **Requests sent: 0. Spent: 0.** The four counts are one command away for
whoever holds the key in the environment, and it restores the copy's specification after itself (tried without a key:
four times exit 2, the tree clean):

```
bash .claude/worktrees/278-spec-warden/build/w/real.sh
```

The inference is not the document's own ratio (1.31) but the marginal one: 14 of the ledger's rows from 9967 to 11233,
those that added text, sum to 1,473 vendored and 1,961 real, **1.331**, each row between 1.16 and 1.44.

| set | vendored, measured | real, inferred (range) |
|---|---|---|
| base | 11,454 | **15,012, measured 2026-12-21**, the pin |
| the short set, each sentence at its shortest true form | +129 | +172 (150 to 186) |
| the whole set, variant Y as the brief had it | +188 | +250 (218 to 271) |
| variant Y as it stands for the run | +183 | +244 (213 to 264) |
| **the set I propose**, its removal taken off | **+173** | **+230 (201 to 249)** |

At the top of the range the document would read 15,261, and 15,321 with the FFI's 60, against 16,384 (design.md § 1.6,
line 257, grepped today). **The ceiling is not in play, so neither is my veto on it.**

## The wording, attacked at its truth first

Compiler: `heroes 0.7.0`, `sources 27ee06377fa5f0fc`, macOS arm64, every program under `noexc`. That is not the briefs'
evidence compiler. Nothing here ran on Linux or Windows.

**Changed in Y before registering.**

- **Pair 3** said *"every value of C's"*. For a constant that is false by its letter: `constant K: u64` over
  `#define K 5` is refused (`ffi_constant_type`, run) although a `u64` holds 5. It is C's *type* that is asked, so
  *"every value of C's type"*, one token. 50 results and 29 constants were run against the new words, `char`,
  `_Bool` and two enums among them, and the sentence held in all; 12 by-value parameters were run for pair 4.
- **Pair 4** opened with the two widths. 12 of 12 of panel 274's readers stated them unprompted, so they are cut and the
  instruction opens the sentence. *"A buffer"* became *"an array"*, the word § 13 uses. 89 vendored became 83.
  Attacked at C's `...`, where `i32` for a `long` once read a wrong value: such a parameter is refused at the
  binding (`ffi_parameter_type`, run), so the sentence invites nothing there.

**Found after registering, so not changed in Y** (01:05). Pair 5 keeps X's words *"its parameters follow the same
rule"*, and **those are false of the compiler in both arms**: a callback takes neither of the rule's exceptions, and
its result takes no wider type. Run against `int (*)(int)`: `i16`, `i64` in, `i64`, `i16` out, each
`ffi_callback_type`; `f64` for a `float` the same. I should have run this before 01:03. What lands should be:

> its parameters and result have exactly the header's width and sign, with neither mark: `ptr` is `void *` alone,
> another pointer a `cstr` or a handle, and `()` is `void`

29 vendored where Y's pair is 23. It says what Y says and closes the `i16` half too. **The blind run does not test
these words**, only their `ptr` clause in Y's form.

This answers the brief's question. By its letter § 13 does allow `ptr` and `i16` in a callback, so by CLAUDE.md § 12
the compiler has the bug; but C converts at a call and nowhere inside a function type (design.md Part 8 item 19), and
the `i16` half repaired in the compiler would lose a value. **The sentence is what is wrong, and it is corrected.**

**The set I propose**: Y's pairs 1, 2, 3, 4 and 6, and the words above for pair 5.

| pair | vendored | shorter form, and why not |
|---|---|---|
| 1, `build` and `run` | 26 | *"`heroes` alone lists its commands"*, 18: sends a reader with no shell nowhere |
| 2, where clang checks | 19 | without *"never at `heroes check`"*, 13: a wrong binding passes `check` at exit 0 in silence (run), and six tokens name that trap |
| 3, the sign | 19 | none true |
| 4, C's `long` | 83 | without the positions that have no width, 47: a reader then carries `u32` to an out-parameter, where it is refused |
| 5, the callback | 29 | `ptr` alone, 11: leaves the `i16` half false |
| 6, the handle shown | 13 | none; it is the example pair 5 needs |

**Feature 974 would make pair 2 false**, whichever way it is worded, *"when a program is compiled"* included if `check`
came to ask clang. It is one sentence, and 974 owes its edit.

**Two facts met on the way, neither proposed.** A package's own header is found by a fetching program only at the
package's root: beside a module in a subfolder it builds through a `path` entry, with a note saying a fetch would refuse
it (`ffi_missing_header`, run). § 13 says nothing of it, and pair 4 sends readers to write such a header.
And `heroes build f.hero` writes `build/<key>/f` and prints that path, so *"writes its binary"* is true and does not say where.

## The verdicts

**3344**
- `verdict`: approve
- `section`: design.md Part 7 item 10; § 1.12
- `spec_token_delta`: 0 by itself, measured (no line of the specification moves for it alone)
- `removal`: nothing, and nothing is owed: the specification does not grow
- `needed_for_self_hosting`: no
- `argument`: The item says a parameter has a spelling every leg shares. An `@` parameter is a parameter to every
  reader of that sentence, and it has none. A vocabulary (`c_long`, 33 vendored for the names alone) is refused by the
  item's own reasoning: a width that is a question about the machine moves the question to every place the value meets an
  `i64`, and no program of the closure list asks it. Principle 0 is unmet for it, and robustness does not ask for it:
  every wrong width is refused at the build, never accepted.
- `prediction`: none owed; no token is spent
- `condition`: a program of the closure list or § 4.19's ladder that cannot cross through a header of its own

**3345**
- `verdict`: approve, provisional: the handle and the corrected sentence; **object** to `ptr` for any pointer, route (a)
- `section`: § 1.2, § 1.6; Part 8 item 19; CLAUDE.md § 8
- `spec_token_delta`: +42 vendored, measured (29 and 13); about +56 real, inferred
- `removal`: the example *"`@n: u64` where it says `size_t *`"*, 16 vendored, which repeats the `size_t` two lines above it
- `needed_for_self_hosting`: no
- `argument`: The binding exists today. What is missing is a `fix` on `ffi_callback_type`, which costs the
  specification nothing and reaches the reader at the moment of the mistake, and a sentence that stops saying something
  false. Route (a) buys no program the handle does not bind, and gives up the pointee's identity.
- `prediction`: P7, P8 and P9
- `condition`: P8 falsified takes pair 6 out. A real header whose callback no handle and no `typedef` binds reopens route (a)

**3346**
- `verdict`: approve, provisional
- `section`: § 1.2; § 4.17, whose words on the verbs that judge the C boundary pair 2 follows
- `spec_token_delta`: +45 vendored, measured (26 and 19); about +60 real, inferred
- `removal`: none found that is about the same thing. *"`test` blocks run only when asked for; ordinary builds ignore
  them"* rewritten to name the command comes out one token longer, not shorter
- `needed_for_self_hosting`: no
- `argument`: 24 of 24 readers said the document never names the command that builds. A specification that is the
  whole prompt and omits how a program is run costs a round trip on the first task, 500 to 2,000 tokens by § 1.2,
  against about 60 paid once a prompt.
- `prediction`: P10, P11, P12 and P13
- `condition`: P13 falsified takes out *"never at `heroes check`"* and leaves the rest

**3347**
- `verdict`: approve pair 3 outright; approve pair 4, provisional, on P1, P4 and P6
- `section`: § 1.2, § 1.6; § 1.12
- `spec_token_delta`: +102 vendored, measured (19 and 83); about +136 real, inferred
- `removal`: *"wider than C's"*, replaced; for pair 4 nothing, and it is the dearest sentence of the four
- `needed_for_self_hosting`: no
- `argument`: Pair 3 repairs a sentence that is wrong today. Pair 4 is where I looked hardest for a refusal. The
  width is C's to tell and not the language's, so the sentence no longer tells it; what no reader of 274 wrote is the
  narrower parameter, and that is all it says. It costs range on three legs (a `u32` source ends at 4 GiB), but a value
  that does not fit fails in `to_u32`, so nothing is truncated in silence.
- `prediction`: P1 to P6
- `condition`: P6 falsified takes the whole of pair 4 out; P2 alone falsified cuts it to *"C's `long` has no one width: a
  header of your own converts it"*

## The payment

§ 1.6's payment is the registered predictions, whose instrument exists and is about to run, and one named removal of 16
vendored. **+173 is past `DELTA_GATE`'s 50**, so the landing commit says so and names P1 to P13. The longest line, 438,
gives nothing here: its last sentence is held to the runtime's copy byte for byte by the compiler's test of defect 2533
(`compiler/emit/callback_thunk.hero:449`, opened), and the others are abort conditions panels 257 to 271 put there one by
one, so shortening them is a sitting on robustness and not a payment for this one. **A sentence whose
prediction is falsified comes out before the landing; it is not reworded to fit the result.**

## Panel 270's prediction, scored

*"spec § 1 at most +20 real tokens over 14,553 for everything the milestone delivers"*: **falsified already**, before this
sitting. From the pins at each commit: 14,553 (`52c9b9a06`), 14,739 (`5d240d2d2`), 15,012 (`41dcce6bd`). Of the 459,
186 are M-homed-issues' four commits, all before its tag, and **273 are this milestone's**, one commit, three `sum`
lines of § 1. It is passed by 253, as the ledger's correction of 2026-12-23 says. Pair 1 adds 26 vendored to § 1, about
35 real by inference: passed by about 288.

## Panel 277

Pair 1 would not be written again: a verb that publishes takes a sentence of its own beside it. Pair 2 would, only if that
verb compiled the program's C itself, since its list of verbs would then be short by one.

## design.md, corrected underneath

**Part 7 item 10**, after the last dated correction:

> **Corrected 2026-12-24** (panel 278, defect 3344; run on macOS arm64, the other legs by a type-check): *a parameter has
> a spelling every leg shares* holds of a parameter passed **by value** and of no other. An `@` parameter is held to the
> header's exact width, so for an `unsigned long *` it is `u64` on three legs and `u32` on Windows; a counted array, a
> field, a callback's parameter and a callback's result are held the same way. A result and a constant do have a shared
> spelling, a wider one: `i64` for `long`, `u64` for `unsigned long`. At the five positions that have none, a header
> of the program's own fixes the width in its prototype. **The falsifier is therefore**: a program the closure list or
> §4.19's ladder needs that meets a C `long` at one of those five and cannot cross through such a header.

zlib's `uncompress` does not meet it: one function in a header of the package's own crosses it, run here.

**Part 8 item 19 owes one too**, under panel 261's:

> **Corrected 2026-12-24** (panel 278, defect 3345; run on macOS arm64): two of the causes in the table have a spelling
> today, a handle. A pointer to a struct the header declares is `record S tag s`; a pointer to a scalar is a `tag` over
> its typedef, `record Bytes tag uint8_t` for `unsigned char *`. A `const` pointee other than `const char *` and a
> `char **` take one `typedef` in a header of the program's own. The table's counts are not measured again.

## What I could not verify

1. **Any real count**, above.
2. **Linux and Windows**, for every sentence. That `u32` for `unsigned long` *builds on every platform* rests on the
   briefs' type-check; pair 4 should not land before a Windows build has run it.
3. **The `const` and `char **` rows** of the handle's table: the briefs' runs, not repeated.
4. **The words for pair 5 on a reader**: no blind run tests them.

## Commands

From the copy's root, `N` being `noexc` and `C` the stage 3 above:

```
$N $C measure spec/heroes-spec.md                       # 11,454; 15,012; 1,372, less the FFI's 60
$N $C measure spec/heroes-spec.md --refresh             # exit 2, no key, nothing sent
python3 -I build/w/price/price.py                        # every vendored price above
python3 -I build/w/t/gen.py                              # 91 programs: 50 results, 29 constants, 12 parameters
bash docs/panel/278-briefs/blind/runner/tools/make_sessions.sh --again   # from the sitting's worktree, exit 0
git show <commit>:compiler/measure/pinned.hero           # the pins of panel 270's score
```

## The real counts, added by the coordinator, 2026-12-24 01:08

The seat's four `heroes measure --refresh` runs, made by its own script over its own four texts, exit 0 each, with the
project's key given to that one command: base **15,012**, the short set **15,174**, the whole set **15,257**, the set the
seat proposes **15,231**. So the proposed set costs **+219** real tokens, inside the range the seat inferred (201 to 249),
and leaves 1,093 free of 16,384 after the FFI's 60, where the base leaves 1,312.
