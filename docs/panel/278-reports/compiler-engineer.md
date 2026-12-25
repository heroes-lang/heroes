# Panel 278, compiler-engineer

Begun 2026-12-24 at 17:09, this text written from 17:42 (`date`). Copy `.claude/worktrees/278-compiler-engineer`, detached at
`b0e2c43de`; the base's compiler `build/stage`, `heroes 0.7.0`, `sources 3a9484ce711b0721`. Every run is macOS arm64, Apple clang.
**Linux and Windows are unrun throughout.** The route's code is `compiler-engineer-route.patch`, beside this file: the sources
of the second compiler, `build/stage-b`, `sources 740b27ac15c8befe`, built from 17:40:44 to 17:42:24, before the round's gate
began. Finished 2026-12-24 at 17:57 with defect 3434, which the coordinator added and which is by reading, no compiler built for it.

## Premises found false, first

1. **3345's route (a), "a thunk of the header's words as `callback_variant.hero` gives it for integers", does not carry to a
   pointer as it stands.** Today a variant's prototypes are written into **every** unit of the program and its body into the unit
   of the module that wrote the function (read in the emitted units of a three-module program). An integer's word means the same
   in all of them; `untagged *` is `unknown type name` where the header is not read, and `struct s *` is `conflicting types`
   (clang, run). The thunk has to move to the unit that binds the function. Built so.
2. **A learned callback is keyed by the C name and the position.** With integers one spelling can pass, so the key was enough.
   With `ptr` learned, a second module that binds the same function with a handle would cross through the first one's table,
   which holds no thunk for it, and C would be handed the bare function (read, never run without the repair). The key now
   carries the callback's spelling; the two bindings in one program run.
3. **Route (a) whole opens a crash the base refuses.** Built first with `const` pointees taken: a callback that hands its
   `const unsigned char *` to `memset` builds and dies of SIGBUS; the base refuses it, and a handle over
   `typedef const unsigned char cbyte;` is refused at the build, `ffi_writable_parameter`. So `const` is not a detail between
   (a) and (b): it decides.
4. **"a counted array ... as `u32`: exit 1"** (3344's table) holds only where the program **calls** it. Declared and never
   called, `@n: [u32] counted_by k lent` against `unsigned long *` builds, exit 0. So `heroes test` on a module of bindings,
   3346's answer for the readers, does not check that position.
5. **The width note is false at more places than the brief lists.** `malloc(n: i64)` is told *"C's `long` is ... 32 bits on
   Windows"*: `malloc` takes a `size_t`, 64 bits there by the note's own sibling. clang prints the type behind the name.
6. **design.md Part 8 item 19's price is stale**: a new `Ty` case is **326** `non_exhaustive` in **133** files (it says 173 in 49).
7. **3434's rule says "two Heroes types over ONE C type", and it never asks whether the C type is one.** Two packages whose own
   headers each write `typedef struct ... ctx;` over two different structs, a handle each, are refused with that sentence (run,
   exit 1). The same two packages with a record of fields each, named `ctx` and no `tag`, build and print `1 2.5`.
8. **And the shape it calls a hole is already allowed under another spelling**: `record div_t`, no `tag`, in two modules of one
   program is two Heroes types over one C type, and builds and prints `3 2`; a swap between the two is `type_mismatch`.
9. **§ 13's *"two records may not name one tag but `void`"* is false by its letter**: a handle and a record with fields over
   `addrinfo` stand in one program (`tests/golden/run/fixedbugs-a-tag-names-a-handle-and-a-record.hero`, panel 153).

## Verdict 3345

- `verdict`: **object** to (a) whole and to (0') alone; **approve (b), as built**: `ptr` for a pointer to any object C lets the
  program write, a `const` pointee refused and told the typedef and the handle that keep it.
- `section`: design.md § 1.12, § 1.7, § 4.17, § 4.19, Part 8 item 19.
- `implementation_cost`: **+179 lines of code over 13 modules, all of `compiler/emit/`**; nothing in the lexer, the grammar, the
  checker, the descriptors, the ownership or the runtime. The seven callback modules go from 2,073 lines to nine of 2,377
  (`wc -l`, tests and comments in). By module, code lines without comments and tests: `callback_variant` 185 to 216,
  `callback_variants` 100 to 88, `callback_learn` 135 to 94, `callback_spelled` new 58, `callback_told` new 96 (the message),
  `c_spellings` 69 to 83 and `ffi_site` 74 to 85 (3344's note), `ffi_narrowed` 148 to 167, five others by one or two.
- `needed_for_self_hosting`: no. The compiler hands C one callback, of integers.
- `argument`: This is elaboration, not core: no type, no syntax, one word learned where an integer's already is. Panel 112's
  R5 refused the adapter until the header's type could be parsed in about 60 lines: `split` and its five helpers are 62, and read
  77 of 77 distinct callback types of 15 real headers. Of those, 36 bind today with `ptr`, `cstr` and numbers, 62 with this
  route, 15 need a typedef for their `const`. (0) is true and stays, but it makes 22 of the 77 write a header of their own.
- `prediction`: at M-delivered-toolchain's close both 3345 cases pass on the CI's three platforms with no platform's own branch
  in `compiler/emit/callback*.hero`, and those files read at most 2,450 by `wc -l`. Wrong if a repair takes them past 2,600.
- `condition`: I would take (a) whole if the sitting also accepts, in words, that a `ptr` result over a `const` pointee is right;
  I would fall back to (0) if a Linux or Windows leg refuses a thunk of this shape.

**The question before the routes.** § 13's *"its parameters follow the same rule"* does allow `ptr` there, by its letter; panel
112 already read it so (*"the document does not have a silence here; it has a ruling"*). No checker decided the contrary: C did,
at the probe, a function pointer's types being identical, and panel 111's R4 gave that refusal its code. Of the two exceptions the
sentence carries, **`ptr` is the compiler's fault and `i16` against `int` is the text's**: C hands the value to the program there,
and a narrower one would lose it. So the text needs one repair too: *each position at the header's own width and sign, `ptr` for a
pointer to anything C lets the program write*. Unmeasured in tokens.

**Run on the defect's own library.** hash-sigs' `hss.h` with no shim, `save: (function(key: ptr, count: u64, context: ptr) ->
bool)`: the base refuses it, `ffi_callback_type`; the route builds it, and the program makes a key, prints `saved 72` from the
callback and exits 0.

**One thing the landing owes and the patch does not hold**: `callback_variant.hero` is 329 lines in the unit `layout` counts, past
the 300 of CLAUDE.md § 11, so the `layout` suite is red on it. `split` and its helpers, which read a header's type and ask nothing
of a variant, are the seam: one more module, about ten lines of heading. Not done, since the gate began before I read that result.

**What (e) waits for**: panel 261's R4, all five duties, unbuilt. A mark is a better answer for one element and none for a buffer.

**Two messages beside it.** `tag int` is refused naming *"C's `struct int`"*, which does not exist; `tag uint8_t`, `char`, `long`,
`short`, `unsigned`, `float` and `double` all check. § 13 allows a tag over a number's typedef by its letter, while
`empty_record` says *"no record holds it"*: that note should add the handle. Neither is in the patch.

## Verdict 3344

- `verdict`: **approve** (a), the sentence corrected underneath, **with the note repaired**; **veto** on (b), `c_long` as a type;
  **object** to (c) and (f).
- `section`: Part 5, § 1.7, § 4.17, Part 7 item 10; for (f), § 4.19's *"this language has no warning level (panel 208)"*.
- `implementation_cost`: the sentence, none. The note, built: `compiler/emit/c_spellings.hero` (194 lines at the base) +14,
  `ffi_site.hero` +11, `ffi_field_told.hero` +2, `ffi_pointee.hero` 0, and part of `ffi_narrowed`'s. **Two texts move in the
  goldens**: `unsupported/fixedbugs-411-a-function-pointer-s-out-parameter-is-held-to-its-width.expected` and the unit test.
- `needed_for_self_hosting`: no.
- `argument`: `c_long` as a case of `IntKind` is 16 `non_exhaustive` in 11 files, and that is only what the compiler counts: every
  arithmetic, literal, comparison and conversion rule needs an answer the checker cannot give, since the width is the target's.
  As an alias it is worse: `n: i64 @ f()` would check here and be `type_mismatch` on Windows, the defect moved into every
  expression. A header of the program's own answers it in three lines, checked by clang. (c) breaks § 13's *"C receives the
  place itself"*. (f) has no place to stand: a diagnostic is exit 1 or nothing.
- `prediction`: at the milestone's close no `.hero` file under `rebel/` or `examples/` declares a C `long` at an `@` parameter.
- `condition`: a program on § 4.19's ladder that must bind such a place and cannot carry a header.

**What the note says now** (run at eight positions): a value parameter, *"`u32` builds on every platform, C converting it
exactly; where the header writes `size_t`, `u64` is every 64-bit platform's"*; an `@` parameter and a field of `long`, *"No one
width is every platform's here: a program that builds on both calls a `static inline` function in a header of its own, which takes
a fixed width and converts"*; `size_t`, *"It is one width on every 64-bit platform, Windows among them"*. **Not built**: the
counted array (`ffi_extent.hero`, about 8 lines, the word width has to reach it) and a callback's integer, now told its width but
not its platform (the learned key keeps clang's `unsigned long` and not the header's `size_t`, about 6 lines).

## Verdict 3346

- `verdict`: **approve** the short sentence, *At `heroes test`, `build` and `run`, clang checks*; **object** to *never at
  `heroes check`*.
- `section`: § 4.17, *"`check` judges the program's text"* (panel 237's R4).
- `implementation_cost`: none in the compiler; 13 vendored tokens by the shared brief.
- `needed_for_self_hosting`: no.
- `argument`: read from the code, `produce.produce` has three callers in `compiler/cli/verbs.hero`: `run_build`, `run_run`,
  `run_test`. `--emit-c` is `build`'s and checks; **`build --dump-ir` does not** (exit 0 on a wrong binding, run); `cli/check.hero`
  names neither clang nor a probe. The check reaches every group of every module the program uses, called or not, but for the
  counted array above; `build` on a file with no `main` stops at `no_entry_point` before it. Feature 974 would make *never*
  false and leave the short sentence true.
- `prediction`: the sentence needs no edit the day 974 lands.
- `condition`: 974 closed as refused: then *never* costs nothing.

## Verdict 3347

- `verdict`: **approve** the corrected `long` sentence, both signs, results and constants; **object** to any text naming `i32` alone.
- `section`: § 1.6, § 4.17, Part 7 item 10.
- `implementation_cost`: none in the compiler: it already does what the sentence says on this platform; Windows is unrun.
- `needed_for_self_hosting`: no.
- `argument`: the repaired note says the same at the point of the mistake, but only on the platform that refuses, so a publisher on
  a Mac never reads it. The sentence is the one place that reaches them. It should also say that `size_t` is not `long`: the
  compiler's own note confused the two. Where no width serves, it should name the header of the program's own, not a workaround
  through `ptr`, whose pointee nothing checks.
- `prediction`: none I can score without the blind run, which is another seat's.
- `condition`: the spec-warden's real token count.

## Verdict 3434

- `verdict`: **approve** the rule held per package; **object** to dropping it inside one author's program.
- `section`: design.md § 4.19 (panels 145, 153 and 170), § 4.17; spec § 13's last sentence on handles.
- `implementation_cost`, by reading, **nothing built**: the rule is **about 9 lines of code in two modules**,
  `compiler/check/tag_kinds.hero` (100 lines) and `compiler/handles.hero` (334). Emitter, descriptors, ownership and runtime: none.
  Beside it, two repairs I would land with it, about 5 lines in `check/render.hero` (243) and about 30 over `handles.hero`,
  `emit/ctype.hero` (548), `emit/ffi_tag.hero` (478), `emit/ffi_incomplete.hero` (413) and `cli/tag_spelling.hero` (152).
- `needed_for_self_hosting`: no. The compiler uses no package.
- `argument`: a correct program is refused in a file nobody may edit. The reason for the rule is a group that names the wrong one of
  two types where clang sees no difference; the group that could do it is written by one author, who has a way on. Two packages'
  groups name each other's handles only through a `use`. Nothing is lost at the program's own calls: handing one package's
  handle to the other is refused at the check today. This removes a refusal and adds no form.
- `prediction`: the commit that closes 3434 prints `true true` on its reproducer and leaves `compiler/emit/ctype.hero`'s
  `new_names_qualified` naming C types as it does, and `tag_kinds.hero` reads at most 130 lines. Wrong if a descriptor's name moves.
- `condition`: a program where a value of one package's handle reaches the other package's C call and the checker is silent.

**What a declaration still carries there.** `source.module_at(s, decl.name.start)` is the module's whole name, `<pa>/a` for a
package's and `a` for the program's own, and `placed.package_of` cuts it to `<pa>/` or `""` (`compiler/module/placed.hero`;
`check/moved_mark.hero` already uses that module, so the layer is an accepted one). The key becomes that prefix and then the tag.
The alias is the program's for the package, whatever another package's catalogue calls it (`module/reached.hero`, `Alias`), so a
package reached by two others is one package and its handle one declaration.

**Where the emitter names the two.** `emit/ctype.hero`, `new_names_qualified`: the functions and the descriptor from the module's
component, so they are two (`h_1paa_0Db_eq` and `h_1pbb_0Base_eq`, read in the emitted C of the two packages below), and the C type
from the author's word, so it is one, `sqlite3 *`. That pair already builds: each package's header with its own typedef over
`sqlite3`, two handles over one C type, prints `true true`.

**The two tables keyed by the tag's word alone**, sound while a word names one handle and not after:
- `struct_tags`, what clang taught a round. Where one package's header has only `struct ctx` and the other's a typedef `ctx`, the
  lesson would spell both `struct ctx *` and a correct program would be refused. The key takes the same prefix.
- `record_by_tag` answers with the **first** record on the tag, at five calls. With two packages a bad header in the second would be
  told at the first's line, the wrong caret panel 153 measured once. It takes the package, or the unit's header.
Both are messages or refusals, never a wrong program let through. By reading: no program can reach either before the rule moves.

**The marks.** `acquiring`, `reaches` and `releasers` key on the declaration and not on the tag, so two handles are two entries and
nothing changes but the comments that call the rule program-wide. `check/contracts.hero` compares only positions of one Heroes
type, so two packages that disagree on `consumes` for `Db` and `Base` are not compared, as they are not today through a typedef.

**Two modules of one author stay refused.** The way on was run: the second module writes `use a` and its group says `db: a.Db`, exit
0, `true true`. The note should say so, and the message should say where the first is declared, which it does not (§ 4.17). **The
program's own module beside a package is the third shape**, refused today too, and the same key answers it.

**What a program that swaps them is told**, run on the pair that builds today: `type_mismatch`, *expected `b.Base`, found
`a.Db`*. **Where the two modules share a last name it says nothing**: *expected `db.Db`, found `db.Db`*, for two packages and for two
folders of one program alike. `check/render.hero`'s `written_name` writes the last part of a module the file does not `use`; it should
write the whole of it, `<pa>/db`. Two SQLite packages with a `db.hero` each will meet it first.

**It is wider than handles.** `record ... tag tm partial` in two packages is refused the same way, so `struct tm`, `struct stat` and
`struct timespec` are too, by the one key.

**The text**: *in one package, two handles may not name one tag but `void`, nor two records with fields*. Tokens unmeasured.

## Found beside, unfiled, for the coordinator

1. **A generic function that calls an `extern` does not build when another module calls it**: `function size<T>(x: T, n: i32) -> i32`
   over `abs`, called from `main.hero`, is `ffi_unknown_name` with a false note; in one module it builds and prints 4. The same on
   two older compilers. A correct program refused. Two searches of the issues found nothing, a statement about my words.
2. **A result over a `const` pointee declared `ptr` can be written**: `memset` over it dies of SIGBUS at `-O0`, and at `-O2` prints
   *written*, exit 0. On the base.
3. **Apple's `_Nonnull` on a callback defeats defect 3014's repair**: `int (* _Nonnull)(void *, unsigned long)` with `n: u64` is
   refused on the base where the same header without the word builds. Repaired by the patch.
4. The counted array never called (premise 4), and `malloc`'s note (premise 5, repaired in part: clang names a builtin by the
   type behind `size_t`, so both answers are now given).
5. **`contract_differs` has 3434's shape.** One package binds `strlen(s: cstr lent)`, the other `strlen(s: cstr)` and hands it a
   lease; each builds alone, and a program with both is refused in the second's file. There a disagreement can be a wrong claim about
   who frees, so it is a question and not a repair I would copy: is no mark a weaker claim, or a contrary one?
6. ***Expected `db.Db`, found `db.Db`***, above: two searches of the issues found none, a statement about my words.

## What I leave unrun

- **Linux, Windows and every CI leg**, for all five defects.
- **3434 whole**: no line of it was written into the compiler. Its costs are estimates by reading, except the file sizes.
- **The unit tests of the second version.** The 1,386 ran on the first, before `const` pointees were kept out; the three modules
  edited after it (`c_spellings`, `callback_told`, `callback_variant`) have their later tests unrun.
- **The full net, `fixedbugs`, `fmt`, `emission` and the fixpoint** on the route. Eight blessed files,
  `tests/emission/run-ffi-a-callback-takes-the-headers-own-integer-words@*.c`, would move: order and hashed names only, compared with the first version's compiler.
- **What the route costs in compile time**, and every token count of a sentence proposed here.

**Against my brief**: two builds of the compiler and not one, because the first showed the crash of premise 3; and the run of the
1,386 tests compiled nearly the whole compiler outside a slot.

## Commands

Exit codes as the shell gave them. `heroes` is the base, `heroes-a` the first edited compiler (`const` taken), `heroes-b` the route.

| command | exit | what it said |
|---|---|---|
| `heroes check compiler/main.hero`, on the final sources | 0 | |
| `heroes test` on a root over the changed modules, first version | 0 | 1386 tests, all passed |
| `heroes build compiler/main.hero -o build/stage-a`, slot 1 | 0 | real 393.38, user 259.93, sys 78.49, other lanes running |
| `heroes build compiler/main.hero -o build/stage-b`, slot 1 | 0 | real 100.60, user 56.23, sys 9.70 |
| `heroes-b build`: `uc an tp ll rs vo fr vd nn nz nr nt sq`, then each run | 0, 0 | thirteen; on the base only `nz`, `nr`, `nt` build |
| `heroes-b build`: `qs srt nft cc hc ro_cb` | 1 | `ffi_callback_type`, a `const` pointee, the typedef in the note |
| `heroes-b build`: `fn ar un ucs wide` | 1 | `ffi_callback_type`: a function, an array, a struct with no name, `cstr` for `unsigned char *`, a width |
| `heroes-a build ro_cb`, then run | 0, SIGBUS | the crash that decided (b) |
| `heroes-b build --sanitize`: `uc rs vo sq`, then each run | 0, 0 | clean |
| `heroes-b build` of three modules on one binding, then run | 0, 0 | 52 52 52 |
| `heroes-b build` of one module with a handle and one with `ptr`, then run | 0, 0 | 7, 8 |
| `heroes build` over `hss.h`, `key: ptr` | 1 | `ffi_callback_type` |
| `heroes-b build` of the same, then run | 0, 0 | `saved 72`, `true 1 true` |
| net, `heroes-b`: `run fixedbugs-3345` and `run ffi-a-callback` | 0, 0 | 2 passed, 0 failed; 1 passed, 0 failed |
| net, `heroes-b`: `unsupported fixedbugs-570` and `unsupported fixedbugs-411` | 0, 0 | 19 passed, 0 failed; 15 passed, 0 failed |
| net, `heroes-b`: `check fixedbugs-172` | 0 | 4 passed, 0 failed |
| net, `heroes-a`: `layout` | 1 | 7 passed, 1 failed: `callback_variant.hero`, 329 lines |
| `--emit-c`, base against `heroes-a`, 495 programs | | two differ: the integer callback's case, and the new one, which the base refuses |
| `git apply --numstat` on the patch | 0 | 30 files, 913 lines in, 322 out, tests and comments in |

Defect 3434, all on the base, `heroes run`:

| program | exit | what it said |
|---|---|---|
| the issue's reproducer | 1 | `duplicate_tag` in `vendor/pb/b.hero` |
| the same, a typedef of `sqlite3` in each package's header | 0 | `true true` |
| that pair, one's handle handed to the other | 1 | expected `b.Base`, found `a.Db` |
| both handles named `Db`, handed over | 1 | expected `b.Db`, found `a.Db` |
| two packages, a module `db` each, handed over; and two folders of one program | 1, 1 | expected `db.Db`, found `db.Db` |
| two modules of one program, a handle each | 1 | `duplicate_tag` |
| two modules, the second's group over `a.Db` | 0 | `true true` |
| the program's own handle beside a package's | 1 | `duplicate_tag` |
| `tag tm partial` in two packages | 1 | `duplicate_tag`, *records with fields* |
| `record div_t`, no `tag`, in two modules; then a swap | 0, 1 | `3 2`; `type_mismatch` |
| two packages, `ctx` over two structs, a handle each | 1 | `duplicate_tag`, *ONE C type* |
| the same two with records of fields | 0 | `1 2.5` |
| that, and `main` holding a value of each | 1 | `ffi_header_refused`, which is right: one unit reads both headers |
| `strlen(s: cstr lent)` in one package, `strlen(s: cstr)` in the other | 1 | `contract_differs`; the second alone, 0, prints `4` |
