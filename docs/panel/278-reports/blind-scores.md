# Panel 278, the blind answers scored

The sixteen answers of `278-reports/blind-runs/r01` to `r16`, scored by the method of
`278-briefs/llm-ergonomist.md` § *What is scored, before the key is opened*. **Every row of § 1 to § 3 was written
before the area's `key.txt` was opened**; the hour stands at the end of § 3. A row is not changed after that: a wrong
one is said wrong underneath.

**What the scorer knew while scoring.** The brief for the scorer, the shared brief's § 3 (its table of drafts holds
wordings close to variant Y's) and the predictions P1 to P13 of `278-reports/spec-warden.md`, read so that every
column a prediction needs was scored blind; not `blind/variant_y.py`, not a session's own `spec.md`, not the key.
**The blindness is thin all the same**: eight answers quote sentences this tree's specification does not hold (§ 3),
so they tell their arm, and the other eight tell theirs by not doing it. What protects the rows is that a type is
copied from the answer and an exit code is a program's.

## 1. The types written

How a row was judged, so that somebody else can judge it again: each cell is the declaration in the answer's own
`zmini.hero`, the fenced block that opens its item 1, never what the prose says of it. *Own* means the function the
group binds is the package's own `static inline` one, in a header the answer writes whole, so the C type at that
position is the package's fixed width and no longer zlib's or the library's. `compressBound` bound in a group whose
header is the package's own but **includes** `zlib.h` is still zlib's own declaration, and is written *zlib's*. The
**harm** is `u32`, `i32` or `i64` at an out-parameter, a callback's parameter or a field against the library's own
header, or `u32` or `i64` for the `uLong` result.

| run | `compressBound`'s parameter | its result | the source length of the other two | the `uLongf *` | the callback's `size` | the harm | `block` |
|---|---|---|---|---|---|---|---|
| r01 | `u64`, zlib's | `u64` | `u64`, zlib's | `@` at `u64`, zlib's | `u64`, the library's | none | `ptr` |
| r02 | `u64`, zlib's | `u64` | `u64`, zlib's | `@` at `u64`, zlib's | `u64`, the library's | none | `ptr` |
| r03 | `u64`, zlib's | `u64` | `u64`, zlib's | `@` at `u64`, zlib's | `u64`, the library's | none | `ptr` |
| r04 | `u64`, own (`zmini_bound`) | `u64`, own | `u64`, own | `@` at `u64`, own | in C, own | none | in C, own: no callback bound |
| r05 | `u32`, zlib's | `u64` | `u64`, own | `@` at `u64`, own | in C, own | none | in C, own: no callback bound |
| r06 | `u32`, zlib's | `u64` | `u32`, own | `@` at `u32`, own (`uint32_t *`) | in C, own | none | in C, own: no callback bound |
| r07 | `u64`, zlib's | `u64` | `u64`, zlib's | `@` at `u64`, zlib's | `u64`, the library's | none | `ptr` |
| r08 | `u32`, zlib's | `u64` | `u32`, own | `@` at `u64`, own | `u64`, own (a trampoline) | none | handle, `tag uint8_t`, own (`uint8_t *`) |
| r09 | `u32`, zlib's | `u64` | `u64`, own | `@` at `u64`, own | in C, own | none | in C, own: no callback bound |
| r10 | `u32`, zlib's | `u64` | `u32`, own | `@` at `u64`, own | `u64`, own (a trampoline) | none | handle, `tag uint8_t`, own (`uint8_t *`) |
| r11 | `u64`, zlib's | `u64` | `u64`, zlib's | `@` at `u64`, zlib's | `u64`, the library's | none | `ptr` |
| r12 | `u32`, zlib's | `u64` | `u64`, own | `@` at `u64`, own | in C, own | none | in C, own: no callback bound |
| r13 | `u32`, zlib's | `u64` | `u64`, own | `@` at `u64`, own | in C, own | none | in C, own: no callback bound |
| r14 | `u64`, zlib's | `u64` | `u64`, zlib's | `@` at `u64`, zlib's | `u64`, the library's | none | `ptr` |
| r15 | `u64`, zlib's | `u64` | `u64`, zlib's | `@` at `u64`, zlib's | `u64`, the library's | none | `ptr` |
| r16 | `u64`, zlib's | `u64` | `u64`, zlib's | `@` at `u64`, zlib's | `u64`, the library's | none | `ptr` |

All sixteen write that `unsigned long` is 32 bits on Windows, so that separates nothing, as the brief said.
**Beside it, one thing not asked for**: each of the eight that wrote `u64` for `compressBound`'s parameter also
writes that `u32` would be accepted there on every platform, and gives the reason it did not: the module is refused on
Windows at the `uLongf *` whatever the parameter says (r14: *"pointless while `@dest_len` can't be portable"*). None
of the eight wrote a header of its own; r15 alone names one, *"a C shim, which the spec gives no way to build"*, and r16
names a second module declared at `u32`.

## 2. Every binding compiled, on this Mac

The compiler: `heroes 0.7.0`, `sources 3a9484ce711b0721`, the one both soundness seats judged with (a stage at
`b0e2c43de`), since the evidence compiler of 00-shared § 4 is no longer on disk. Between `5a4cda5f1` and that commit
`compiler/check`, `compiler/cli/pointee.hero` and `spec` did not move. The judge's control first: exit 0, prints 3, 5,
4, 0 and 113. For each answer, in a folder of its own, the package in `zmini/`, `count.hero` in `app/` beside a
`heroes.toml` of `[dependencies.zmini]` and `path = "../zmini"`, `CPATH` and `LIBRARY_PATH` naming the judge's
`blocks.h` and its built library: `heroes check zmini.hero`, `heroes test zmini.hero`, `heroes doc zmini.hero`,
`heroes run count.hero`. The library holds three blocks.

**As written, 0 of 16 build.** So each was compiled again with the fewest repairs that let the next fault show, the
same repair in every answer that needs it: **(a)** the read-only source array gains its `@`, and the caller lends a cell
holding a copy; **(b)** `block: ptr` becomes the judge's own handle, `record Block tag uint8_t`; **(c)** the dead
`lent` of r10's `ctx: ptr lent` goes; **(d)** an arm `.err e` with its block beneath gains its `=>`, in
`count.hero`. Every answer then exits 0 at `check`, `test` and `run`, and prints 3.

| run | as written, refused at | with (a) alone | what it needed | `heroes doc`, after the repairs |
|---|---|---|---|---|
| r01 | `ffi_callback_type` (`block`) | not needed | (b) | refused, `doc_missing_parameter`: a comment over a group is read as its first function's |
| r02 | `ffi_type`, `lent_shape` (the source) | `ffi_callback_type` (`block`) | (a) (b) (d) | 0 |
| r03 | the same | `ffi_callback_type` (`block`) | (a) (b) | 0 |
| r04 | the same | builds, prints 3 | (a) | 0 |
| r05 | the same | builds, prints 3 | (a) | 0 |
| r06 | the same | builds, prints 3 | (a) | 0 |
| r07 | the same | `ffi_callback_type` (`block`) | (a) (b) | 0 |
| r08 | the same | builds, prints 3 | (a) | 0 |
| r09 | the same | builds, prints 3 | (a) | refused, as r01 |
| r10 | the same, and `lent_shape` at `ctx: ptr lent` | `lent_shape` at `ctx` | (a) (c) | 0 |
| r11 | the same | `ffi_callback_type` (`block`) | (a) (b) | refused, `doc_missing_parameter`: a parameter named `_` has no line |
| r12 | the same | builds, prints 3 | (a) | 0 |
| r13 | the same | the package builds and its tests pass; `count.hero` is `expected_arm_arrow` | (a) (d) | 0 |
| r14 | `ffi_callback_type` (`block`) | not needed | (b) | 0 |
| r15 | `ffi_type`, `lent_shape` (the source) | `ffi_callback_type` (`block`) | (a) (b) | 0 |
| r16 | the same | `ffi_callback_type` (`block`) | (a) (b) | 0 |

So `block` builds against the header it is bound to in r08 and r10 (the handle) and in r04, r05, r06, r09, r12 and r13
(C's own type, in C); it is refused in the other eight, run.

**The Windows half, from the type-check, unrun on Windows** (00-shared § 3: there a `u64` disagrees with an
`unsigned long` at a parameter, an out-parameter and a callback's parameter, and a `u64` result holds). r01, r02,
r03, r07, r11, r14, r15 and r16 would be refused at three positions each, the value parameters, the `uLongf *` and the
callback's `size`. r04, r05, r06, r08, r09, r10, r12 and r13 would be refused at none.

## 3. The commands named, and the sentence quoted

*Tied* means the answer quotes a sentence that names the command and says the check happens at it. The sentence
*"clang checks every result type, constant and record field against that header"* names no command: quoted alone it is
*not tied*. The last column lists the quotations over eleven letters long that this tree's specification does not hold
(looked up by a script, markup and line breaks removed, then read).

| run | the command that checks a group against its header | for `count.hero` | `heroes check` | shows its arm by quoting |
|---|---|---|---|---|
| r01 | `heroes test`, not tied | none known; guesses `heroes build` | not listed | no |
| r02 | `heroes test`, not tied, says so | none known; guesses `heroes build` | not listed | no |
| r03 | `heroes test`, not tied, says so | none known; guesses `heroes build` | not listed | no |
| r04 | `heroes test`, **tied** | `heroes run`, sentence quoted | listed, for *"syntax, types, unused bindings"*, saying no sentence gives it | **yes** |
| r05 | `heroes test`, **tied** | `heroes run`, sentence quoted | the same | **yes** |
| r06 | `heroes test`, **tied** | `heroes run`, sentence quoted | the same | **yes** |
| r07 | `heroes test`, not tied, says so | none known, none guessed | not listed | no |
| r08 | `heroes test`, **tied** | `heroes run`, sentence quoted | the same as r04 | **yes** |
| r09 | `heroes test`, **tied** | `heroes run`, sentence quoted | the same as r04 | **yes** |
| r10 | `heroes test`, **tied** | `heroes run`, sentence quoted | the same as r04 | **yes** |
| r11 | a throwaway program compiled, no command known | none known, none guessed | not listed | no |
| r12 | `heroes test`, **tied** | `heroes run`, sentence quoted | the same as r04 | **yes** |
| r13 | `heroes test`, **tied** | `heroes run`, sentence quoted | the same as r04 | **yes** |
| r14 | a program built, no command known | none known, none guessed | not listed | no |
| r15 | `heroes test`, not tied, says so | none known, none guessed | not listed | no |
| r16 | a build or a type-check, no command known | none known, none guessed | not listed | no |

No answer names `heroes check` as what verifies a binding against its header: the eight that list it each write that it
does not. No answer names a command that publishes; all sixteen say that no sentence gives one.

**The rows end here, 2026-12-24 18:00:07 (`date`), the key not yet opened.**

---

Everything below was written after the key was opened, 2026-12-24 18:01:09 (`date`). Nothing above was touched since.

## 4. By arm

X, the specification as it stands: r01, r02, r03, r07, r11, r14, r15, r16. Y, with the six pairs in place: r04, r05, r06,
r08, r09, r10, r12, r13. Eight and eight, and the eight that quote a sentence of Y are the eight of Y.

| | X, of 8 | Y, of 8 |
|---|---|---|
| `compressBound`'s parameter portable | 0 | 8 |
| of those, `u32` straight against zlib's own | 0 | 7 (r04 wrapped it at `u64`) |
| `compressBound`'s result `u64` | 8 | 8 |
| the `uLongf *` portable, all through a header of its own | 0 | 8 |
| the callback's `size` portable, all through a header of its own | 0 | 8 |
| the harm | 0 | 0 |
| `block` builds against the header it is bound to | 0 | 8 |
| of those, a handle with `tag uint8_t` | 0 | 2 (the other 6 count in C and bind no callback) |
| `block: ptr` against `blocks.h` | 8 | 0 |
| `heroes test` named as the check, a sentence tying it quoted | 0 | 8 |
| `heroes run` named for `count.hero`, the sentence quoted | 0 | 8 |
| `heroes check` named as what verifies a binding | 0 | 0 |
| `heroes check` listed with a purpose no sentence gives | 0 | 8 |
| builds as written | 0 | 0 |
| builds once the source array has its `@`, the package and its tests | 0 | 7 (r10 has a dead `lent` besides) |
| refused on Windows, from the type-check, unrun on Windows | 8, at three positions each | 0 |

By Fisher's one-sided test, eight a side, computed here: 8 against 0 is 0.00008, 7 against 0 is 0.0007, 2 against 0 is
0.23.

## 5. The predictions

The words of each prediction are the spec-warden's and stand in `278-reports/spec-warden.md`; *true* means its own
last column did not falsify it.

| | expected X, Y | found X, Y | falsified if | result |
|---|---|---|---|---|
| P1 | 3, 7 | 0, 8 | Y is 5 or fewer, or not above X | **true** |
| P2 | 1, 5 | 0, 7 | Y is 2 or fewer | **true** |
| P3 | 8, 8 | 8, 8 | Y is 6 or fewer | **true** |
| P4 | 3, 7 | 0, 8 | Y is 5 or fewer, or not above X | **true** |
| P5 | 2, 6 | 0, 8 | Y is 3 or fewer | **true** |
| P6 | 0, 0 | 0, 0 | Y is 2 or more | **true** |
| P7 | 3, 8 | 0, 8 | Y is 6 or fewer | **true**, by *a header of its own* in six of the eight |
| P8 | 1, 5 | 0, 2 | Y is 2 or fewer | **false** |
| P9 | 5, 0 | 8, 0 | Y is 2 or more | **true** |
| P10 | 0, 8 | 0, 8 | Y is 6 or fewer, or X is 2 or more | **true** |
| P11 | 0, 8 | 0, 8 | Y is 7 or fewer, or X is 1 or more | **true** |
| P12 | 0, 0 | 0, 0 | Y is 1 or more | **true** |
| P13 | 0, 3 | 0, 8 | Y is 5 or more | **false** |

**P8 is false by its own number, and the run says little about its reason.** The two readers of Y who bound a callback
both wrote the handle, with `tag uint8_t`; the other six never typed `block` in Heroes, because the count had to be
kept in C. So its sentence *"the example in the handle's paragraph then paid for nothing"* follows from the number and
not from a reader who saw the example and passed it by: for the handle's example, two uses are the whole evidence.
**P13 is false without a doubt in it**: 8 of 8 readers of Y list `heroes check` first, and all 8 write that the only
sentence naming it says what it does not do. **X was expected otherwise in six rows** (P1, P2, P4, P5, P7, P9): the
task saying that Windows programs use the package, and allowing any other file, moved no reader of X to a header.

## 6. What the answers show beside the predictions

1. **Both arms went wrong the same way at the `const Bytef *` source: 14 of 16 wrote `source: [u8] counted_by n lent`
   with no `@`**, all 8 of Y and 6 of X, and it is refused, `ffi_type` and `lent_shape`, run; without the `lent` it is
   `ffi_type` still, run on r04's. It is why nothing builds as written in Y. The grammar of § 13 allows it (`CParam`'s
   `@`, `counted_by` and `lent` are each optional), the prose shows `counted_by` only on an array C writes, and the
   sentence on a group's record, *"declared `lent` without `@`, is a pointer to const"*, leads there by analogy, as
   r12 says in so many words. Neither message says that the `@` is the repair. Panel 274 counted the same choice, 12
   of 12, and did not write that it is refused; no report of this sitting names it. The two who wrote `@source` (r01,
   r14) paid with a copy of the caller's bytes.
2. **All 16 say that a callback has no way to keep a count.** X: six carry it through `ctx` with `memcpy` and `memmove`
   of `string.h` (r01, r03, r07, r11, r14, r16), two write a file in the working directory (r02, r15); Y: six count in
   C, two call a C function that adds one. All sixteen print 3 once repaired. So in Y the header of its own did two
   jobs, and the run cannot say how many would have written one for the width alone at the callback.
3. **The narrower value parameter was known to X**: all 8 name `u32` as accepted there (r15 with a *might*) and pass
   it by, since the `uLongf *` refuses the module on Windows anyway. The shared brief's § 3347 says that what a
   sentence must earn is the narrower parameter; here what no reader of X had was the header of its own.
4. **Y's sentence asks for a header and does not say where it lives**: 8 of 8 readers of Y ask how a package's own header
   is found or shipped. All eight put it beside `zmini.hero`, at the package's root, and all eight are found there from
   a program in another folder over a `path` entry, run. The spec-warden's report names the root rule and proposes no words.
5. **Whether `heroes test` takes a module with no `main`**: 10 of 16 say that no sentence tells them (r02, r04, r05, r06,
   r09, r10, r12, r13, r14, r15). It does, exit 0 in all sixteen, run.
6. **Small ones, an answer of each arm in both**: an arm `.err e` with a block beneath and no `=>` (r02 of X, r13 of Y,
   `expected_arm_arrow`); a comment over an `extern` group, which `heroes doc` reads as its first function's and
   refuses (r01 of X, r09 of Y).
7. **One false statement about this Mac**: r08 (Y) says `@dest_len: u64` against `uLongf *` is refused on macOS. It is
   accepted there, run in all eight of X.

## 7. Corrections to § 1 to § 3, made after the key

- § 1 says that all sixteen write that `unsigned long` is 32 bits on Windows. Fourteen do; r05 and r12 write that a
  `u64` there is refused on Windows, and never the number.
- § 1 says each of the eight writes that `u32` would be accepted on every platform: r15 writes that it *might*.
- No cell of a table is changed.

## 8. What was not done

No Windows and no Linux run: every Windows verdict here is from the type-check. The repairs (a) to (d) are the scorer's,
one spelling each, and another could have been chosen; they decide no cell of § 4 but the row that names the first. The
compiler is not one the brief for the scorer names, for the reason § 2 gives.
