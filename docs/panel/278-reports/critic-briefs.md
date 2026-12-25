# Panel 278, the completeness critic, first pass: the six briefs against the world

Begun 2026-12-24 00:11, this file written from 00:26 (`date`), at `76287524c`. No verdict on the proposal. No paid run,
no API request, no write to GitHub, no commit. Everything ran on one Mac (arm64), on battery, a load of 59 as it began (`uptime`). The compiler is the briefs' evidence compiler (`heroes 0.7.0`,
`sources 47c1e8d4213d4cf7`), never rebuilt here; every compiler, clang and built program ran under `noexc`. For the
programs started by `heroes run`, `timeout` stood outside `noexc`, around the compiler too, not inside it as asked; no crash report of today was left. My programs stand in `.claude/worktrees/278-critic/` (`a` to `e`), outside the tree's history: what a seat needs is
printed below. **Windows and Linux: nothing was built or run there.** "Seven targets" below is `clang -target <t>
-ffreestanding -fsyntax-only`, a type-check.

## 0. The four findings that change a seat's question

**K1. Defect 3345's headline is false: `unsigned char *` in a callback has a spelling, today, with no header of the
program's own.** Spec § 13, lines 457 to 460: a record *"with a `tag` and no fields is a **handle**, C's pointer to that type"*.
The tag may name a typedef of a number, and `uint8_t *` is `unsigned char *`:

```
extern "ucharp.h"  # static inline int each(int (*f)(unsigned char *, void *), void *ctx)
    record Bytes tag uint8_t
    function each(f: (function(b: Bytes, ctx: ptr) -> i32), ctx: ptr) -> i32
```

Exit 0, prints 7. The body reads the buffer (`memcpy(@into: [u8] counted_by n lent, from: Bytes, n: u64)`: printed 7 and 9)
and fills it (`memmove(dest: Bytes, @src: ...)`: printed 456). **The very function of the issue binds with no shim**:
`hss_generate_private_key` of the vendored `hash-sigs/hss.h`, `update_private_key: (function(private_key: KeyBytes,
len_private_key: u64, context: ptr) -> bool)`, built at exit 0, linked, run: 64 bytes handed over, `true`. The writer tried
`tag void`, which is `void *`, and stopped there. By pointee, all run:

| the header's pointee | `ptr` | a handle, the library's header as it is | a handle over one `typedef` in a header of the program's |
|---|---|---|---|
| `unsigned char`, `uint8_t` | refused | **builds**, `tag uint8_t` | not needed |
| `signed char` | refused | **builds**, `tag int8_t` | not needed |
| `char` | refused | **builds**, `tag char` | not needed |
| `int` | refused | **builds**, `tag int32_t` (`tag int` is `reserved_word`) | not needed |
| `struct s` | refused | builds, `tag s` (the brief says so) | not needed |
| `const void` | refused | refused | **builds**: `typedef const void cvoid;`, and libc's `qsort` sorted three bytes |
| `const unsigned char` | refused | refused | **builds**: `typedef const unsigned char cbyte;` |
| `const struct s` | refused | refused | **builds**: `typedef const struct s const_s;` |
| `char *` (`char **`) | refused | refused | **builds**: `typedef char *char_p;`, and `sqlite3_exec` ran its callback |

So six of the brief's ten refused pointees bind as the header stands, and the other four with one line of C and no
trampoline. `uint8_t *`, `int8_t *` and `int32_t *` are `unsigned char *`, `signed char *` and `int *` under all seven targets
(`_Generic`, type-check). What the handle costs, run: it is no `ptr` (`type_mismatch` where a `ptr` is asked), so
each C function that reads the buffer is declared with the handle's type; another module may declare the same C function
with `ptr`, and both build in one program. **What is left of 3345**: no message names the route (`ffi_callback_type` gives no `fix`
for a pointer), and the `const` and `char **` pointees need one line of C.

**K2. "Nothing else does" (00-shared § 3, 3347) is false: a constant has a shared spelling too.** `constant LIM_L: i64` over
`#define LIM_L 5L` and `constant LIM_UL: u64` over `5UL` build here, are held by the same macro as a result
(`HERO_RET_INT`, `HERO_RET_U64` in the emitted C) and pass it under all seven targets. The compiler already says it, on a
refused constant: *"a result or a constant may be wider than C's: `u64` holds every value of it on both"*. And B1's list
misses a position that has none: **a callback's result** (`long (*)(int)`: `-> i64` builds, `-> i32` is
`ffi_callback_type`). A field has a way out B1 does not name: `partial` with the `long` left out builds.

**K3. The width is not what the readers lacked.** Panel 274's report, § Choice points, task 2, item 3, and its table's row
*"recorded: Windows `uLong` is 32 bits, noted"*: 8 of 8, 2 of 2, 2 of 2. All 12 wrote `u64` **and all 12 said that
`unsigned long` is 32 bits on Windows, with no such sentence in front of them**. The briefs give the first half alone. What nobody
wrote is the narrower value parameter. So a sentence that opens *"C's `long` is 32 bits on Windows and 64 elsewhere"*
pays for what 12 of 12 knew.

**K4. The short draft for 3347 misleads on the program the defect comes from.** *"C's `long` is 32 bits on Windows and 64
elsewhere: `i32` for a parameter and `i64` for a result build on both"* names no `unsigned long`; zlib's `uLong` is one. A reader
who applies it writes `i32` in and `i64` out, and both are refused, run: `ffi_parameter_type` (*"a different sign"*) and
`ffi_return_type`. The whole draft says `u32` and `u64` and is right. It is the 36-token draft, inside "the short ones together, 91".

## 1. Facts checked

| # | fact, where | command | what it said | |
|---|---|---|---|---|
| 1 | the four issues open, `adjacent` (shared) | `gh issue view` | OPEN, `class:adjacent`, four of four | holds |
| 2 | the author's ruling of 2026-12-23 is nowhere in the tree (shared) | `grep -rniE 'minor defects\|2026-12-23'` over the rules, `CLAUDE.md`, the records, `ROADMAP.md` | two hits, neither the ruling | holds, for those words |
| 3 | design.md:4311 and its quotation, Part 7 item 10; the issue's 4253 (shared) | `grep -n`, `sed` | as quoted, under Part 7 | holds |
| 4 | 3344's table: `@n: u64` prints 5, `u32` and `i64` refused; value `u64`, `u32` print 8 (shared) | run | as written | holds |
| 5 | counted array, field, callback's parameter: `u64` builds, `u32` refused with the three codes (shared) | run | as written | holds |
| 6 | the pointee's question under seven targets: `u64` on the Unixes, `u32` on Windows (shared) | `clang -target`, seven | as written | holds, a type-check |
| 7 | B1 and "four positions hold the exact width" (shared) | run | a callback's **result** holds it too | **false**, K2 |
| 8 | the note at `c_spellings.hero:144` and its words (shared) | `grep -n` | as quoted; the same advice again at line 159, for `size_t` | holds |
| 9 | "for an `@` parameter no width builds on both", the note's fault (shared) | run at each position | true, and the note is printed at a **field** as well, which has no call to convert at | holds, short |
| 10 | spec § 13: *"C receives the place itself, which it may keep"* (shared, route c) | `sed` | the sentence goes on *"only while the place does not move"* | **false** as quoted |
| 11 | `each` with `ptr` refused with the message printed (shared) | run | as written | holds |
| 12 | `ptr` against eleven pointees: `void *` alone builds (shared) | run, eleven | as written | holds |
| 13 | *"a callback whose header parameter is `unsigned char *` has no spelling"* (shared, title of 3345) | run, seven programs and the real `hss.h` | it has one | **false**, K1 |
| 14 | the spellings the writer tried are refused; `const char *` is `cstr`, `struct s *` a handle (shared) | run, nine (`@b: u8` is `ffi_type`) | as written | holds |
| 15 | `ptr` outside a callback takes any pointee, `const` dropped (shared) | run, six | exit 0, six of six | holds |
| 16 | spec § 13: *"parameters follow the same rule"*, *"what a `ptr` points at"* (shared) | `sed` | lines 437 and 419 | holds |
| 17 | "read so, the specification allows `ptr` here" (shared, the question) | run `i16` against `int` in a callback | the same clause has a second exception, *"a parameter C converts exactly (`i16` against int)"*, and in a callback it is refused | short: see § 2 |
| 18 | "design.md **Part 7 item 19**", 173 errors in 49 files (shared, route c) | `grep -n '^19\.'`, the heading above it | the figures are there, and it is **Part 8** item 19, line 4842; Part 7 has no item 19 | **false** |
| 19 | `ffi-callback-const-pointee.hero` pins `qsort`; line 18 *"a hole with a diagnostic"* (shared) | `sed`, `grep -n` | as written | holds |
| 20 | seven callback modules, 2,073 lines; `callback_variant.hero` 404 (shared, compiler-engineer) | `wc -l` | 2,073; 404 | holds |
| 21 | `hss_shim.h`, 54 lines, is "the real one" of route (d) (shared, ffi-pragmatist) | `wc -l`, `sed` | 54; its own comment gives **two** reasons, the pointee and *"a Heroes callback reaches no value of its caller's"*: it carries the state's path | holds, short |
| 22 | a header of the program's own works, three lines of C and one `typedef` (shared, route d) | run | exit 0, prints 7 | holds |
| 23 | spec's verbs `add`, `doc`, `test`, at 35, 38, 66, 403 (shared) | `grep -n 'heroes [a-z]'` | as written | holds |
| 24 | 3346's table, eight commands (shared) | run | as written; `run kit.hero` is 1, `no_entry_point` | holds |
| 25 | `heroes` alone lists its commands, exit 0 (shared) | run | exit 0 | holds |
| 26 | clang judges at `build`, `run`, `test`, never `check` (shared, draft) | run: a module nothing reaches, a function nothing calls, a missing header | refused at every verb tried (all three for the first), exit 0 at `check` in all three | holds |
| 27 | spec's platform words at 340, 411, 438, none on a width (shared) | `grep -n -i` | as written | holds |
| 28 | the twenty results of 3347 (shared) | run, twenty | as written | holds |
| 29 | *"a result ..., a value parameter ..., **and nothing else does**"* (shared) | run, and the macro under seven targets | a constant does | **false**, K2 |
| 30 | value parameter `i32`/`u32`, result `i64`/`u64` serve both kinds (shared) | the build's `-W` flags and the macros, seven targets | accepted, seven of seven | holds, a type-check |
| 31 | `measure`: 11,454, 15,012, 60, 1,312 free; ten drafts, 91 and 142 together (shared) | `heroes measure`, offline | each figure as written; 1.31, 119 and 186 follow | holds |
| 32 | `DELTA_GATE` is 50 (shared, spec-warden) | `grep` | 50, in **vendored** tokens: both sets, 91 and 142, are past it | holds |
| 33 | the evidence compiler's version and key; this tree's key (shared) | `--version`, `provenance.tree_sources` | as written | holds |
| 34 | "between the two, `git diff c055dd981 7c26a0042`" (shared § 4) | `tree_sources` of `c055dd981` and of the 24 commits before it that touch `compiler` or `runtime` | `c055dd981` is `7d7ed82d7bef7cc5`; **none is `47c1e8d4213d4cf7`**. The binary (14:51) is older than the commit (15:31), so it was built from another state, which I did not find | **false** |
| 35 | three runtime files, 191 lines, in that diff (shared) | `git diff --stat` | as written. And from `95ee3a049` (14:45, before the binary) to today `compiler/emit`, `compiler/check`, `pointee.hero`, `compiler/measure` and `spec` are unchanged | holds |
| 36 | 109 programs run again from 23:57 to 00:00 (shared) | `find -name '*.hero'` | 135 files; which ran is not recorded | unrun |
| 37 | no branch, worktree or file held 278 (shared) | `git log --all`, `for-each-ref`, `worktree list` | the briefs' commit alone | holds |
| 38 | panel 237's R4, 261's R4, 274's R10 (shared) | read in each sitting | as told; 237's R4 names **four** verbs, `--emit-c` too, and design.md:2648 to 2658 already says when clang judges | holds |
| 39 | builds of 214 s and 258 s (shared) | `grep` in 274's briefs | 214.66 read, the second beside it | holds |
| 40 | a load of 29; "nothing owed before the first signed head" (shared) | | a moment gone; a judgement | unrun |
| 41 | every path the seats are sent to, `verification.md` § The batch, `hero_program_sources`, the panels' files | `ls`, `grep` | all there | holds |
| 42 | the note is *"handed out at every position"* (compiler-engineer 3) | run, seven positions | an `@` parameter, a value parameter and a field print it; a counted array and a callback print no width note; a result and a constant print another, which is right | **false** |
| 43 | *"is `@destLen: ptr` really the only shimless spelling"* (ffi-pragmatist 2) | run | `@n: ptr` is **refused**, `ffi_parameter_type`; `n: ptr` builds | **false** |
| 44 | Windows and Linux builds of 3344 and 3347 (ffi-pragmatist 1) | | no box was started | unrun |
| 45 | "33 of 90 lines said more than the page" (historian) | `grep` in `records.md` | as written | holds |
| 46 | line 438 is the longest, 628 words of 7,001; *publish* at 32 and 36 (spec-warden) | `awk`, `wc -w`, `grep` | as written | holds |
| 47 | panel 270's line 438 and its 14,553; 459 (spec-warden) | `sed`, arithmetic | as written | holds |
| 48 | a refresh is three requests (spec-warden) | `refresh.hero` | two probes and the document | holds |
| 49 | a request costs 0 (llm-ergonomist) | the quotation in 274's spec-warden brief | the page was not read again | unrun |
| 50 | 0.179, 0.187 and 0.319 a session, 7.599924 USD, lines 463 and 464 (llm-ergonomist) | `grep -n` | as written | holds |
| 51 | "about 5.7 to 10.2" and "2.9 to 5.1" (llm-ergonomist) | arithmetic | right as products, and the low ends are the price of the task that binds **nothing**; both tasks here bind | holds, misleading |
| 52 | Fisher 0.003 and 0.038 (llm-ergonomist) | computed | 0.0035 and 0.0385 | holds |
| 53 | the record, 12 of 12 `u64` "for every position", as X's whole record (llm-ergonomist) | 274's report | half of it: 12 of 12 also noted the 32 bits | **false** by omission, K3 |
| 54 | the out-parameter and the callback's buffer "not asked before" (llm-ergonomist) | `grep` in 274's report | 12 bound `destLen`; one says its *"out-parameter would be refused there"* | **false** for the out-parameter |
| 55 | 24 of 24, 21, 12 of 12 and 10, for 3346 (llm-ergonomist) | the issue's body, the report | as written | holds |
| 56 | task 3350 open, its repair at `66d6b0e95`, not here; `--bare`, `Read` alone, `key.txt` (llm-ergonomist) | `gh`, `git show`, `merge-base` | as written | holds |
| 57 | 274's runner, brief, model, and `claude` 2.1.352 (llm-ergonomist) | `ls`, `grep`, `claude --version` | as written | holds |
| 58 | "no folder name in it names a sitting, a repository" (llm-ergonomist) | 274's `area.txt`, `scan.py` | the area's own path ends `278-llm-ergonomist` under the repository's name, and 274's scan read `cwd-path=seen` in all 33 transcripts | **false** |

## 2. The corrections, with the words

**`00-shared.md`**

- § 1, B1: *"... an `@` parameter, a counted array, a field, a callback's parameter and a callback's result of a C `long` have
  none; a result and a constant have a wider one."*
- § 1, B2: *"(3345) a callback's buffer has a spelling today, a handle whose `tag` names the pointee's typedef (`record Bytes tag
  uint8_t`), and no message says so. Which is owed: the message that names it, the sentence that shows it, or `ptr` for any object
  pointer through the thunk C calls."*
- § 1, B4: *"... what to write for it and for `unsigned long`, ..."*
- § 3, title of 3345: *"a callback whose header parameter is `unsigned char *` is refused `ptr`, and nothing names the handle that
  binds it"*. After *"a `tag void` handle, each refused"*, add: *"`record Bytes tag uint8_t` builds and prints 7, and binds
  `hss_generate_private_key` itself with no shim (critic, K1, with the table by pointee)."*
- § 3, 3345's question, add: *"The same clause also excepts 'a parameter C converts exactly (`i16` against int)', and in a
  callback `i16` against `int` is refused, run: C hands the value to the program there, and the narrowing would lose it. Read by
  its letter the sentence is false of the compiler twice, and one of the two must not be repaired in the compiler."*
- § 3, 3345's routes, first in the list: *"**(0)** the handle, today's form: `ffi_callback_type` gains a `fix` naming it, § 13 or
  design.md Part 8 item 19 an example; the `const` and `char **` pointees through one `typedef`."*
- § 3, route (c) of 3345: *"design.md **Part 8** item 19"*. And route (d): *"the tree's real one also carries the path of the key's state
  to the callback, a second reason that no route here removes"*.
- § 3, 3344: *"So **five** positions hold the exact width: an `@` parameter, a counted array, a field, a callback's parameter and its
  result"*. Route (c)'s quotation: *"C receives the place itself, which it may keep only while the place does not move"*.
- § 3, 3347: *"a result of a C `long` has a spelling both kinds of platform take (`i64`), a constant has the same one, a value parameter
  has one (`i32`, at half its range on three legs); for `unsigned long`, `u64`, `u64` and `u32`. No other position tried has one."* And add:
  *"All 12 of panel 274's readers already said that `unsigned long` is 32 bits on Windows; none wrote the narrower parameter."*
- § 3, the tokens: against the 36-token draft, *"names no `unsigned long`: on zlib's `uLong` it yields `i32` and `i64`, both refused"*.
  And: *"`measure` gives no verdict on a changed specification until its pin is refreshed (exit 1, `STALE`, run), so landing any of
  3345 to 3347 needs one `--refresh`, whatever the author says of the four counts."*
- § 4: *"it was built at 14:51 on 2026-12-23, and no commit searched has its key (`c055dd981`'s is
  `7d7ed82d7bef7cc5`). From `95ee3a049`, 14:45, to this worktree, `compiler/emit`, `compiler/check`, `compiler/cli/pointee.hero`,
  `compiler/measure` and `spec` are unchanged (`git diff --stat`)."*

**`compiler-engineer.md`**

- Point 1 opens: *"First route (0): what does it take for `ffi_callback_type` to propose `record <Name> tag <typedef>` where the pointee is a
  number or a struct, and is a `tag` over a number's typedef meant? (`empty_record` says 'where the type is a number, no record holds
  it', and `tag uint8_t` builds.) Then route (a), built, and what it gives that (0) does not."* The grep adds `docs/panel/145-*` and `152-*`,
  the handle's sittings.
- Point 3: *"handed out at three positions: an `@` parameter, a value parameter and a field (critic, row 42). At the first and the third no
  call can convert. The `size_t` note at line 159 gives the same advice."*
- Beside it, two messages for the same seat: `tag int` is refused as *"C's `struct int`"* while `tag char` builds; and `ffi_type` on `@b: u8` says
  *"where C hands a place to fill or to read, ... a `ptr` names it"*, which for `unsigned char *` is refused at the next build.

**`ffi-pragmatist.md`**

- Point 2: *"`@destLen: ptr` is refused (`ffi_parameter_type`); `destLen: ptr` is the shimless spelling, and it runs here over eight
  zeroed bytes the program allocates, read back as eight little-endian bytes. Is it right on Windows, where C writes four of them, and what does it lose?"*
- Point 3: *"`hss_generate_private_key` binds today with `record KeyBytes tag uint8_t` (critic, K1), `qsort` and `sqlite3_exec` with one
  `typedef` each: repeat them on Linux and on the box, and add route (0) to the routes compared."*
- Point 4 adds the handle over a `typedef const`: the body can hand it to a C function that writes. Is that the hazard of panel 112 already open?
- Point 6: `build --emit-c` refuses too; add it to the verbs.

**`historian.md`**: question 2 adds *"and do they let a program name the pointee's type there (Rust's `*mut u8`, `ctypes`' `POINTER(c_ubyte)`), as
our handle does?"* Nothing false found.

**`spec-warden.md`**: 3345's bullet adds *"the handle's sentence, lines 457 to 460, already gives the spelling: is an example there worth more than a
clause on `ptr`?"*; 3347's adds K3 and K4; point 6 says *"**Part 8** item 19"*; point 1 adds that a landing needs one refresh in any case.

**`llm-ergonomist.md`**: § 4 below.

## 3. The routes no brief lists

1. **3345, the handle** (K1): no compiler change to bind, a message and perhaps an example. It keeps the pointee's identity, which `ptr` gives up.
2. **3345, the diagnostic alone**: CLAUDE.md § 8 asks that a refusal carry its repair; this one carries none for a pointer.
3. **3347 and 3344, told by the tool and not by the text.** The compiler reads the header's own words (`unsigned long`) while it accepts `u64`, and
   says nothing; it speaks only where the build has already failed. Could `test` and `build` say *this position holds on this platform alone*?
   It would reach the publisher who runs macOS, whom no sentence of § 13 reaches at the right moment. Whether the language has a place for a
   message that refuses nothing is a question I did not run.
4. **3344, `destLen: ptr`** over a zeroed buffer: run here, an inference on Windows.
5. **3346, `check` itself says it**: `check` exits 0 in silence on a file that is one `extern` group. One line there, naming `heroes test`, starts no clang
   and leaves feature 974 its own question.
6. **3346, design.md § 4.17 has the sentence** (2648 to 2658): four verbs, `check` never. § 13 can take its words rather than new ones.

**Facts that are questions, and go out as such**: that B2 needs a form at all (K1); that § 13 *"allows `ptr` already"* (row 17); that the reader lacks the
width (K3); that a binding made portable by `i32` is a good one, since a `size` past 2^31 then cannot be passed on the 64-bit legs either.

## 4. The paid run

**Does it leak?** Between the two variants, no: three files with the same names, the order in `key.txt` alone. The project: the specification
names the language in its first lines, in both arms alike, so that is not a leak of this page. Two small ones: the area's folder
says `278-llm-ergonomist`, seen by a session in its working directory; call it `.claude/worktrees/278-r/`, and add *panel 278* and the four issue
numbers to the runner's `names.txt`, which stops at 274. And **task 1's third question gives the answer's shape away**: *"on which of the three
systems it is accepted"* tells both arms that the systems differ, before the module is written.

**Is what it scores sound?** Not as written, in three places. (a) Variant Y carries 3345's sentence, `ptr` for any pointer, and *"every binding is compiled
with the sitting's compiler"*, which refuses `ptr` there: Y's readers would be scored wrong for obeying Y. Either route (a) is built first, or Y shows
the handle. (b) X's record omits that 12 of 12 knew the width (K3), so *"notes that it differs"* separates nothing; the one key worth counting is
**the type written at each position** (value parameter, result, out-parameter), and whether it builds under both type-checks. (c) The expected cost
is that of sessions that bind: 0.319 each, so about 10.2 for 32 and 5.1 for 16, not a range that starts at 5.7 and 2.9.

**Is it needed?** Not to rule: K1, K2 and K4 were settled by a compiler for nothing, and the sitting never blocks. It answers one thing a compiler cannot:
whether a reader who has the new sentence writes `u32` for a `uLong` parameter, and does not then write `u32` or `i32` where it is wrong.

**Would 16 answer it? Yes. Recommendation: 16 sessions, 8 and 8, bound 10.00 USD, and not before the sitting has fixed its sentences.** Task 1 is the one
that reads 3347 and the check's half of 3346. Its third question becomes *"For each declaration, say why you chose each type"*. Task 2's callback fits in
the same module as a fourth function, over `blocks.h`, with one line asking for the commands from file to number: then 16 sessions read all four defects,
and the callback's `unsigned long len` gives 3347 one more position. The second 16 buy only a cleaner separation of two tasks whose keys do not touch.
At 8 against 8 the run sees a sentence that works (8 against 4: 0.038) and not one that helps a little (8 against 5: 0.10). If the author says no, nothing
in the resolution is lost but the reading of the new words, and the registered prediction stands for the next run.

If the folded task cannot be made without steering, the fallback is task 1 alone, same 16, same bound; never the 32.

## 5. What I did not verify

Any build on Windows or Linux; the evidence compiler rebuilt from this tree; the vendor's page on token counting; the writer's hours and its count of 109; a reader's
behaviour, everywhere. The handle route was run on scalars, structs, `hss.h`, `stdlib.h` and `sqlite3.h` of this Mac, never under `--sanitize`.
