# Panel 278, shared brief: four places where the text of the language at the C boundary is short or wrong

Written 2026-12-23 from 23:50 to 2026-12-24 (`date`), in the worktree `.claude/worktrees/dt-sitting-277`, at
`7c26a0042`; **corrected 2026-12-24 from 00:28 (`date`) after the critic's first pass**
(`docs/panel/278-reports/critic-briefs.md`), whose corrections were each run again before they entered, those that
come from the critic's run alone saying so. **No seat has run and no session has been paid for.** Every number, path
and count carries the command that produced it; a fact read from a record and not run again says so.
M-delivered-toolchain, a FULL panel: the specification moves.

**Where it comes from.** Until this commit these four defects were question B of panel 277's briefs
(`7c26a0042`), beside the package index. They are cut out whole because the index waits on a question of
hosting none of this needs. No branch, worktree or tracked file held the number 278 that night (`git log --all --
'docs/panel/278*'`, `git for-each-ref`, `git worktree list`, `ls .claude/worktrees`: nothing); read it again on
the day.

**Why it sits.** By the author's ruling of 2026-12-23, relayed by the coordinator and read nowhere in the tree,
the milestone's minor defects are repaired before it closes, and these four, 3344 to 3347, all open and `adjacent`
(`gh issue view`), touch the language's text (CLAUDE.md § 4). **Nothing here is owed before the index's first
signed head.** Whether it is owed before the next release is the coordinator's: a release's number moves with the
specification (`.claude/rules/records.md` § Release tags), and this is the sitting that moves it.

## 1. The proposal, in ten lines

A text to attack, put together by the brief's writer and marked where it is only a reading. It is not a
resolution, and a seat that finds a route it leaves out is doing the seat's work.

```
B1. (3344) design.md Part 7 item 10 is corrected underneath: a VALUE parameter of a C `long` has a width every leg shares,
    a result and a constant a wider one; an `@` parameter, a counted array, a field, a callback's parameter and its result none.
B2. (3345) a question of what the text TEACHES, not of what the language lacks: a callback's buffer binds today as a handle,
    `record Bytes tag uint8_t`, and nothing says so. The refusal names the handle in a `fix`, § 13 shows one; `ptr` for
    any object pointer, through the thunk C calls, is then an ease to weigh and not a hole to fill.
B3. (3346) spec § 1 names `heroes build` and `heroes run`; § 13 says at which commands clang checks a group.
B4. (3347) spec § 13 says what to write for C's `long` and for `unsigned long` where one width serves every platform and
    where none does, and that a result or a constant takes any integer type that holds every value of C's.
```

## 2. What is already decided, and by whom

Read, not run. **The seats record real objections to these and do not stage dissent**
(`.claude/skills/panel/SKILL.md` step 1).

- *Spec beats compiler* (CLAUDE.md § 12).
- Robustness before Principle 0 and before the spec's budget, a new form included (the author, 2026-11-22,
  CLAUDE.md § Precedence).
- Panel 261's R4: a mark in an `extern` callback's type refused until the thunk C calls clears and checks each
  slot, still owed.
- Panel 237's R4: `heroes check` runs no clang (read through feature 974, open).
- Panel 274's R10: a version whose package holds an `extern` group is built on each leg of the CI before it is
  published. It is what will show a publisher the width of a `long` on Windows, after the fact.
- **What panel 277 may add here**: if it gives `heroes` a verb that publishes, spec § 1 owes a sentence that would
  stand beside 3346's. 277 prices its own; this sitting rules 3346 without waiting for it.

## 3. The four defects, reproduced

All on macOS arm64 with the compiler of § 4, first between 23:20 and 23:31 by the hand that wrote the first text and
**again from 23:57 to 00:00 for this one** (`date`), 109 programs and the twenty results of 3347's paragraph, each
answer below as it was. Linux and Windows are **unrun** but for the type-check named.

### 3344: design.md says a parameter has a spelling every leg shares, and an out-parameter has none

The sentence, `docs/design.md:4311` (`grep -n 'spelling every leg shares' docs/design.md`; the issue read it
at 4253), Part 7 item 10, *Corrected 2026-11-06*: *"the falsifier above names a **parameter**, and a parameter
has a spelling every leg shares, a narrower width C converts exactly: `i32` for a C `long` on all four CI
legs [...] What has no shared spelling is a **field**"*.

```
extern "w.h"  # static inline void w_set(unsigned long *n) { *n = 5; }
    function w_set(@n: u64)

function main()
    n: u64 @= 0
    w_set(@n)
    print(n)
```

| declared here | outcome |
|---|---|
| `@n: u64` | exit 0, prints 5 |
| `@n: u32`, `@n: i64` | exit 1, `ffi_parameter_type` |
| a value parameter `w_twice(n: u64)`, `(n: u32)` | exit 0 both, 8 |
| a counted array, a record's field and a callback's parameter of `unsigned long`: `u64` | exit 0 |
| the same three as `u32` | exit 1: `ffi_parameter_type`, `ffi_field_type`, `ffi_callback_type` |

The question the compiler asks of the pointee, its size and its sign, put to `clang -target <t>
-ffreestanding -fsyntax-only`: `u64` holds and `u32` fails on macOS arm64, Linux x86-64, Linux arm64 and
musl; `u64` fails and `u32` holds on Windows x86-64, Windows arm64 and MinGW. **A type-check, not a Windows
build.** So **five** positions hold the exact width, not only the field: an `@` parameter, a counted array, a
field, a callback's parameter and a callback's **result** (`long (*)(int)`: `-> i64` builds, `-> i32` is
`ffi_callback_type`, run). A field has one way out: `partial` with the `long` left out builds and prints 2, run.

**Found beside it, unfiled**: the compiler's own note says of a C `long` that *"a program that must build on
both declares the width it means there and converts at the call"* (`compiler/emit/c_spellings.hero:144`, and line 159
again for `size_t`). Run at seven positions: an `@` parameter, a value parameter and a field print it; a counted array
and a callback print no word on the width; a result and a constant print another note, which is right (*"may be wider than
C's: `i64` holds every value of it on both"*). A value parameter can follow the advice; at an `@` parameter no width
builds on both, and a field has no call to convert at.

Routes: **(a)** the sentence corrected underneath, and the note; **(b)** a name for C's own width, `c_long` and
`c_ulong`, item 10's vocabulary; **(c)** the compiler converting through a place of the header's width and copying
back, against spec § 13's *"C receives the place itself, which it may keep only while the place does not move"*;
**(d)** a header of the program's own, which works today; **(e)** *(the critic's; run by the critic and again here, an
inference on Windows)* `destLen: ptr`, no mark, over eight zeroed bytes the program allocates, read back as eight
little-endian bytes: builds with no header of the program's, prints 5. `@destLen: ptr` is refused,
`ffi_parameter_type`. **(f)** *(the critic's, unrun)* the tool says it: `build` and `test` read `unsigned long` in the
header while they accept `u64`, and could say that this position holds on this platform alone. The item's falsifier
asks for a program *"the closure list or §4.19's ladder needs"*: is zlib's `uncompress` one?

### 3345: a callback whose header parameter is `unsigned char *` is refused `ptr`, and nothing names the handle that binds it

```
extern "ucharp.h"  # static inline int each(int (*f)(unsigned char *, void *), void *ctx) { return f(0, ctx); }
    function each(f: (function(b: ptr, ctx: ptr) -> i32), ctx: ptr) -> i32

function seen(b: ptr, ctx: ptr) -> i32
    _ = b
    _ = ctx
    return 7

function main()
    print(each(f: seen, ctx: nullptr))
```

`error[ffi_callback_type]: `f` of `each` is not the callback the header declares — clang read the header, and
it says `int (*)(unsigned char *, void *)``, exit 1. The first parameter as `ptr`, one header per pointee,
run: `void *` builds and prints 7; `const void *`, `char *`, `signed char *`, `unsigned char *`,
`const unsigned char *`, `uint8_t *`, `int *`, `struct s *`, `const struct s *` and `char **` are each refused.
`const char *` binds as `cstr` and `struct s *` as a handle, `record S tag s`; for `unsigned char *` the
writer also tried `cstr`, `str`, `i8`, `u8`, `[u8]`, `@b: u8` and a `tag void` handle, each refused.

**It has a spelling today, and this brief's first text said it had none** (found by the critic, K1; every row run
again here on 2026-12-24 at about 00:30). Spec § 13, lines 457 to 460: a record *"with a `tag` and no fields is a
**handle**, C's pointer to that type"*, and the tag may name a `typedef` of a number:

```
extern "ucharp.h"
    record Bytes tag uint8_t
    function each(f: (function(b: Bytes, ctx: ptr) -> i32), ctx: ptr) -> i32
```

| the header's pointee | a handle, the header as it stands | a handle over one `typedef` in a header of the program's |
|---|---|---|
| `unsigned char`, `uint8_t` | builds, `tag uint8_t` | not needed |
| `signed char`; `char`; `int` | builds, `tag int8_t`; `tag char`; `tag int32_t` (`tag int` is `reserved_word`) | not needed |
| `struct s` | builds, `tag s` | not needed |
| `const void` | refused | builds: `typedef const void cvoid;`, and libc's `qsort` sorted three bytes |
| `const unsigned char` | refused | builds: `typedef const unsigned char cbyte;` |
| `const struct s` | refused | builds: `typedef const struct s const_s;` |
| `char *` (`char **`) | refused | builds: `typedef char *char_p;`, and `sqlite3_exec` ran its callback |

`hss_generate_private_key` itself binds against the vendored `hss.h` with no shim, its `update_private_key` taking
`KeyBytes`, `record KeyBytes tag uint8_t`: 64 bytes handed over, `true`. The body fills the buffer too
(`memmove(dest: Bytes, ...)`, printed 456). `uint8_t *`, `int8_t *` and `int32_t *` are `unsigned char *`,
`signed char *` and `int *` by `_Generic` under the seven targets (a type-check). **What it costs**, run: a handle is
no `ptr` (`type_mismatch`), so each C function that reads the buffer is declared with the handle's type, and `calloc`
cannot give one (`ffi_return_type`). Never run under `--sanitize`, nor on Linux or Windows.

**The same `ptr` outside a callback takes any pointee**: as a result from `unsigned char *`, `const unsigned
char *` and `const void *`, and as an argument to the first two, all exit 0; a `const unsigned char *` result
handed on to an `unsigned char *` parameter builds too, exit 0, so `const` is already dropped there.

**A question before the routes**: spec § 13 says a callback's *"parameters follow the same rule"* as a parameter, and
that rule excepts *"what a `ptr` points at"*. Read so, the specification allows `ptr` here already and the compiler is
the one with the bug (CLAUDE.md § 12). Is that what the sentence says? The same clause also excepts *"a parameter C
converts exactly (`i16` against int)"*, and in a callback `i16` against `int` is refused, run: there C hands the value
to the program, and the narrowing would lose it. By its letter the sentence is false of the compiler twice, and one of
the two must not be repaired in the compiler.

Routes: **(0)** *(the critic's; the binding run by both, the message unbuilt)* the handle, today's form:
`ffi_callback_type` gains a `fix` that names it, and § 13 or design.md Part 8 item 19 shows one; the `const` and
`char **` pointees through one `typedef`. It keeps the pointee's identity, which `ptr` gives up; **(0')** *(the
critic's, unbuilt)* the message alone, since CLAUDE.md § 8 asks a refusal to carry its repair and this one carries
none for a pointer; **(a)** `ptr` stands for any object pointer, C calling a thunk of the header's words as
`compiler/emit/callback_variant.hero` gives it for integers since defect 3014; no new spelling; **(b)** (a) but a
`const` pointee refused, as `tests/golden/fixedbugs/ffi-callback-const-pointee.hero` pins today for `qsort`; **(c)** a
new spelling (design.md **Part 8** item 19, line 4842, counted what a new type case cost: 173 errors in 49 files, at
its date); **(d)** the header of the program's own, which works: written and run, three lines of C and one `typedef`;
the tree's real one is `rebel/generators/package_index/signer/hss_shim.h`, 54 lines, which also carries the path of
the key's state to the callback, a second reason no route here removes; **(e)** marks, `@b: u8`, through panel 261's
R4, for a pointer that is one element. The callback modules of `compiler/emit/` are seven and 2,073 lines
(`wc -l compiler/emit/callback*.hero`).

### 3346: no command that builds or runs, and none that checks a group

`grep -n 'heroes [a-z]' spec/heroes-spec.md` shows `add` (35, 38), `doc` (66) and `test` (403) and no other
verb. A header declaring `int bad_one(void)` bound `-> cstr` in `kit.hero`:

| command | exit |
|---|---|
| `heroes check kit.hero`, `heroes doc kit.hero` | 0 |
| `heroes test kit.hero`, **the file holding no `test` block** | 1, `ffi_return_type` |
| `heroes check main.hero`, a program that uses it | 0 |
| `heroes test`, `build`, `run` of that program | 1 |
| `heroes build kit.hero` | 1, `no_entry_point` |
| `heroes build --emit-c` of that program | 1, `ffi_return_type` (run 2026-12-24) |

The readers' doubt, that a file with no `test` block has no command that checks it, is false of `heroes
test`. The sentence in question: § 13, lines 413 to 415, *"clang checks every result type, constant and
record field against that header"*. `heroes` with no word prints the list of its commands, exit 0.
Feature 974 (open) would have a group checked with no `test` and no `build`; a sentence naming three commands
is one it would move. **Routes the first text left out**, both the critic's: `heroes check` itself says so, one line on a
file that holds an `extern` group, naming `heroes test` and starting no clang (**unbuilt**); and § 13 takes the words
design.md § 4.17 already has, lines 2648 to 2658, *"the four verbs that compile the program's C, `build`, `run`, `test`
and `--emit-c`"*, never `check` (read again here).

### 3347: a C type whose width a platform decides

`grep -n -i 'windows\|platform' spec/heroes-spec.md` prints three lines, 340, 411 and 438, and none says a width
differs. Results, run: `unsigned int` takes `u32`, `i64`, `u64` and refuses `i32`; `int` takes `i32`, `i64` and
refuses `u32`, `u64`; `unsigned long` takes `u64` and refuses `i64`, `u32`; `long` takes `i64` and refuses `u64`,
`i32`; `size_t` takes `u64` and refuses `i64`. The rule is *an **integer** type that holds every value of C's*, and
`f64` for a C `float`: `int` declared `-> f64` is refused though a `f64` holds every `int` (run 2026-12-24; the first
text had *a type*). The specification says *"wider"*, which `int` to `u64` is, and it is refused.

With 3344's table: **a result of a C `long` has a width both kinds of platform take (`i64`), a constant has the same one
(`constant LIM_L: i64` over `5L` and `LIM_UL: u64` over `5UL` build, run), and a value parameter has one (`i32`, at half
its range on three legs); for `unsigned long`, `u64`, `u64` and `u32`. No other position tried has one.** On Windows
every half is read from the type-check and the rule, **unrun**.

**The width is not what the readers lacked.** All 12 of panel 274's readers of that task wrote `u64` for `uLong`,
**and all 12 said that `unsigned long` is 32 bits on Windows**, with no such sentence in front of them (its report,
line 572, and the row at 430: 8 of 8, 2 of 2, 2 of 2). What none wrote is the narrower value parameter. So what a
sentence must earn is that.

### The tokens

`heroes measure spec/heroes-spec.md`, from the worktree's root: `maximum` 11,454, a lower bound by its own
words; **`real` 15,012** (`claude-opus-5`, pinned 2026-12-21), the binding number; the ceiling 16,384
(design.md § 1.6), 60 of it held for the FFI, so 15,072 is judged and 1,312 are free. Drafts, each written
into a copy of the file and measured the same way; **the figures are the vendored `maximum`'s difference, a
lower bound, never the real price**:

| draft | + | the words |
|---|---|---|
| 3345, the reading made plain | 12 | *its parameters follow the same rule, `ptr` standing for any pointer C hands it,* |
| 3346, build and run | 26 | *`heroes build f.hero` writes its binary, and `heroes run f.hero` builds and runs it.* |
| 3346, the list instead | 20 | *`heroes` alone lists its commands, `build` and `run` among them.* |
| 3346, the check, short | 13 | *At `heroes test`, `build` and `run`, clang checks* |
| 3346, the check, whole | 19 | *At `heroes build`, `run` and `test`, never at `heroes check`, clang checks* |
| 3347, the sign | 4 | *a result may be any type that holds every value of C's*: **false of `f64` for an `int`** |
| 3347, the sign, corrected | 18 | *a result or a constant may be any integer type that holds every value of C's, and `f64` for a C float* |
| 3347, `long`, short | 36 | *C's `long` is 32 bits on Windows and 64 elsewhere: `i32` for a parameter and `i64` for a result build on both.* **It names no `unsigned long`: on zlib's `uLong` it yields `i32` and `i64`, both refused, run** (critic, K4) |
| 3347, `long`, short, corrected | 52 | the same with *a result or a constant*, and *`u32` and `u64` for `unsigned long`* |
| 3347, `long`, whole | 81 | the same, `unsigned long`, and *a field, an out-parameter or a callback's parameter of it has no one spelling: a header of your own converts it* |
| 3347 by a vocabulary (3344's route b) | 33 | `c_long` and `c_ulong` where the header says `long` and `unsigned long`: the names alone, nothing of how such a value meets an `i64` |
| 3345, the handle shown | 13 | *`record Db tag sqlite3` is `sqlite3 *`, `tag uint8_t` is `unsigned char *`, and `tag void` is `void *`* |
| 3345, the handle in the callback's paragraph | 23 | *`ptr` being `void *` alone there and another pointer a `cstr` or a handle* |
| the first short ones together | 91 | two of them false, above |
| the first whole ones together | 142 | |
| **the six pairs of the blind run's variant Y together** | **188** | `blind/variant_y.py`, every sentence true of the compiler as it is: 26, 19, 18, 89, 23, 13 |

3344 by itself costs the specification nothing. At the document's own ratio (15,012 over 11,454, 1.31) the short set
would be about 119, the whole set about 186 and variant Y's about 246 real tokens: **an inference; the real count is
the spec-warden's, and it is an API request: the coordinator says when.** `measure` gives no verdict on a changed
specification until its pin is refreshed (exit 1, `STALE`, run on a copy with one line added), so landing any of 3345
to 3347 needs one `--refresh` whatever is said of the drafts' counts. `DELTA_GATE` is 50
(`tests/harness/suite_spec.hero`), in vendored tokens: every set is past it, and the commit says what paid.

## 4. The compiler and the copies

- **The programs of § 3** stand in `build/277/` of the worktree above, which git ignores: they go with the
  worktree, so what a seat needs is printed above.
- **The evidence compiler** is `.claude/worktrees/dt-reserved/build/own-stage2`: `heroes 0.7.0`,
  `sources 47c1e8d4213d4cf7` (its `--version`). **It is not this tree's**: `provenance.tree_sources`
  (`.claude/hooks/provenance.py`) gives `57527ab6008356b8` for this worktree. **It was built at 14:51 on 2026-12-23
  from a state no commit searched holds**: `c055dd981`'s key, which the first text named as its source, is
  `7d7ed82d7bef7cc5`, and none of the 24 commits before it that touch `compiler` or `runtime` has the binary's (the
  critic's search). From `95ee3a049`, 14:45, to this worktree
  `git diff --stat 95ee3a049 HEAD -- compiler/emit compiler/check compiler/cli/pointee.hero compiler/measure spec runtime`
  shows three files of the runtime alone, 191 lines added. A seat that rests a verdict on a run repeats it with its
  own.
- **Your copy** is `.claude/worktrees/278-<seat>/`, made with `git worktree add --detach` at the commit that
  carries these briefs, then `rm -rf build`; your compiler is the first stage whose `--version` reads the
  tree's key, built from the seed in it (`clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`, then
  `./heroes build compiler/main.hero -o <stage>`). Each stage is its own command, in the background: panel 274's
  record reads 214 s and 258 s for stages 2 and 3 beside other work. Never another seat's copy, never the
  trunk's binary. **A build waits its turn**: `uptime` read a load of 29 as this was written.
- **Your report** is `docs/panel/278-reports/<seat>.md`, in the coordinator's worktree, written as you go.
- **No paid run, no API request, no write to GitHub, no push.** The one paid run, § 5's last row, is the coordinator's to
  start, never a seat's. `gh auth status`, never `gh auth token`.
  **Nothing on `~/.heroes-index-keys` or on a key's stick is read, listed or run.**
- The repository is public: no personal path and no user name in a report.
- A program that may not end is built and its binary run under `timeout`, its output to `/dev/null` or
  through `head -c`.

## 5. The seats, and why all five

| seat | what only it holds |
|---|---|
| compiler-engineer | the thunk, the note, a new type, priced in the live tree |
| ffi-pragmatist | real headers, and Windows, where nobody has run any of this |
| spec-warden | one budget over four sentences, and each sentence's truth |
| historian | how other languages say C's `long` and a callback's pointer |
| llm-ergonomist | whether a reader writes the right binding from the new words: **a paid run, authorised by the author on 2026-12-24 at about 00:31** (the coordinator's relay): 16 sessions and no more, 20 USD the ceiling of everything it spends. It starts on the coordinator's word, once the spec-warden's prediction stands in its report |

## 6. What the writer could not verify

1. **Any build on Windows or Linux** of § 3's programs. The two widths of `long` rest on a type-check with Apple's
   clang under seven targets; the Windows half of 3347's sentence is an inference from it. So is `destLen: ptr` there.
2. **The tree's own compiler** (§ 4): the difference named there is read over the paths listed and no others.
3. **The real price of every draft.** The vendored counts are lower bounds, and 1.31 is one document's ratio.
4. **Whether spec § 13 already allows `ptr` in a callback**: the writer's reading of one sentence, against
   `tests/golden/fixedbugs/ffi-callback-const-pointee.hero:18`, which calls the case *"a hole with a diagnostic"*.
5. **The blind run's cost and its model**: arithmetic on another sitting's sessions; only the free preflight ran.
6. **The author's ruling of 2026-12-23** on the minor defects, and their yes of 2026-12-24 to the blind run: the
   coordinator's relay.
7. **That a binding made portable by `i32` is a good one**: a size past 2^31 then cannot be passed on the 64-bit legs either
   (the critic's question, unrun).
