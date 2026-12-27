# Panel 278: where a program names what a pointer points at, nothing takes the name away; a C type whose width the platform decides is chosen by its values; and two packages may each bind one C type

**Status: ratified by the author's reading on 2026-12-25** (§ Author's verdict); provisional until then. Convened by the coordinator of M-delivered-toolchain on the author's
ruling of 2026-12-23 that the milestone's minor defects are repaired before it closes: four of them, 3344 to 3347, touch
the text of the language, and 3434 joined while it sat. A full panel. The coordinator ruled each open point on 2026-12-24
at 18:15 and the open doors after 18:24; a subagent wrote this page, the specification's words and design.md's from the
rulings and `278-reports/` (briefs: `278-briefs/`). **No time below is a claim of speed.**

## The proposal, as put to the seats

From `278-briefs/00-shared.md` § 1, verbatim:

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

**The question it did not ask**, the critic's and the one it answers: *where the program names a pointee, does anything
ever take the name away?*

## How it sat

- **The critic read the briefs first**: 58 facts checked, the false ones corrected before a seat read them. Defect 3345's
  own title was among them: `unsigned char *` in a callback has a spelling today. Then it ran what the reports contradicted.
- **The compiler-engineer** built a compiler that takes `ptr` in a callback, to judge it; **the ffi-pragmatist** bound six
  real callbacks and a zlib package three ways, on macOS and Linux arm64; **the historian** opened its pages that day.
- **No seat ran Windows.** The writer of this page did, one compiler on four platforms (`278-reports/text-runs/`): macOS
  arm64, Linux arm64 and x86-64, Windows x86-64. Every platform claim of the new text rests on those runs.

### The paid run

The author allowed 16 sessions and 20 USD on 2026-12-24 (the coordinator's relay). Sixteen sessions of `claude-opus-5-5`, eight with the specification
as it stood (X) and eight with six proposed pairs in it (Y), wrote a package over zlib and a callback library: **7.823467
USD, and 0.80 charged at its cap for a first try whose cost could not be read, 8.623467 in all.** Scored before the key was opened.

| of 8 | X | Y | | of 8 | X | Y |
|---|---|---|---|---|---|---|
| `compressBound`'s parameter portable | 0 | 8 | | `heroes test` tied to a sentence | 0 | 8 |
| the `uLongf *` and the callback's size portable | 0 | 8 | | `heroes run` named, its sentence quoted | 0 | 8 |
| `block` builds against its header | 0 | 8 | | a type the new words led wrong (the harm) | 0 | 0 |
| `block: ptr`, refused | 8 | 0 | | **builds as written** | **0** | **0** |

8 against 0 is 0.00008 by Fisher's one-sided test. The spec-warden registered thirteen predictions before the first session:
**eleven held; P8 and P13 did not.** P13: all eight of Y listed `heroes check`, which no sentence gives a use, so *never at
`heroes check`* came out. P8: two of Y wrote a handle `tag uint8_t`, five expected, so its example came out too, until the
reading below. Nothing built as written: 14 of 16 left the `@` off an array C only reads (R7), and
the other two wrote `block: ptr`.

### The critic's free reading

P8's number said little: six of Y's eight counted in C and never typed the pointer. So six readers more, three with the example
and three without, wrote a callback with no C file allowed. They were subagents, handed the project's contract, a memory index and
a git status, which all six say; both arms carry that leak, so only the difference between them is read. **With the example the
handle, three of three, accepted; without it `cstr`, three of three, refused** (0.05). By the rule written before the
launch the example enters. None of the six was right as written: what stopped the three who had it was `lent` on a handle (two)
and R7's array (one). `278-reports/reading-n5/`.

## The verdicts

| seat | verdict | section | cost | prediction | condition |
|---|---|---|---|---|---|
| compiler-engineer, 3344 | **approve**, the note repaired; **veto** on a type `c_long` | Part 7 item 10, § 1.7, § 4.17 | note built, +27 lines and part of one more module | § Predictions, 1 | a rung of § 4.19's ladder that cannot carry a header |
| compiler-engineer, 3345 | **object** to `ptr` for every pointee and to the message alone; **approve** `ptr` where C may write, as built | § 1.12, § 1.7, § 4.17, § 4.19, Part 8 item 19 | +179 lines, 13 modules, built | 2 | falls back to the handle if a leg refuses its thunk |
| compiler-engineer, 3346, 3347 | **approve** both; **object** to *never at `heroes check`* | § 4.17, § 1.6 | none | 3 | 974 refused: then *never* costs nothing |
| compiler-engineer, 3434 | **approve** the rule per package; **object** to dropping it inside one program | § 4.19, § 4.17 | about 9 lines, and 35 beside, by reading | 4 | a swap of two packages' handles the checker misses |
| ffi-pragmatist, 3344 | **approve** with three amendments: the class, a note that works, the type under a typedef | Part 7 item 10, § 4.19, § 1.12 | a zlib package, 15 lines and a header of 24 | 5 | a needed program that cannot carry a header |
| ffi-pragmatist, 3345 | **object** to `ptr` as an ease; **approve** the handle, two packages repaired | Part 8 item 19, § 4.19, § 1.12 | 0 to 9 header lines a callback | 6 | `ptr` returns if a pointee keeps its identity, which is a handle |
| ffi-pragmatist, 3346, 3347 | **approve**, *of the modules compiled*; the general form | § 4.17; Part 7 item 10, § 1.6 | +151 vendored for its three | 7 | 974 landing; a Windows refusal of either |
| spec-warden, all four | **approve**, provisional; **object** to `ptr` for any pointer | § 1.2, § 1.6, § 1.12, Part 8 item 19 | +173 vendored, **+219 real**, 16 removed | P1 to P13, scored | a falsified sentence comes out |
| llm-ergonomist | the paid run is its seat | | | | |
| historian, advisory | **approve** B1, B4 and the handle; warns that an alias hides the mistake | the historical appendix | | | a language with no name for `long` that bound such cells for years |
| completeness critic | no verdict | | | | |

## Disagreements, stated plainly

1. **`ptr` in a callback.** The compiler-engineer built it and approves; the ffi-pragmatist and the spec-warden object. The critic
   ran the build: three programs that are compile errors today become memory corruption, two of them at exit 0 (101 for 605;
   7 for 107, a key overwritten). It saves 7 headers over 77 real callback types and binds nothing a handle does not. Refused, R1.
2. **A name for C's `long`.** The historian: seven languages have one, .NET added it late. The compiler-engineer: a veto, since the
   width is the target's and no rule of arithmetic can be answered. The ffi-pragmatist: a literal would fit it on four targets
   and not on three. No seat asked for it. R3.
3. **Which words for a width.** *The narrowest for a parameter, the widest for a result* (the ffi-pragmatist) is false of
   `wchar_t`, which differs by sign. By values, R4.
4. **How to let two packages share a tag.** Exempt a tag that names a number (the ffi-pragmatist), or key it by package (the
   compiler-engineer). Two packages over `sqlite3` need the second. R6.
5. **A line told where a build passes here and would not on Windows.** The ffi-pragmatist would build it; the compiler-engineer
   sees no place for it. **Ruled after the seats, not built**: a line that tells and does not refuse is a class of its own,
   which no diagnostic of this compiler is today, so it is filed as a feature for a sitting of its own. R4's words and the
   refusal on the platform where the build fails stand meanwhile.

## The critic's findings, answered

| finding | taken by |
|---|---|
| C1, C2: the callback under `ptr`, and what it buys | R1 |
| C3, a library's `uint_fast32_t` parameters differ on Linux; C4, the note misses a typedef | R3 |
| C5, C6: by values; a mask of ones, a size past 4 GiB | R4; those two want a header of one's own |
| C7, C8: which words of 3346 stay; a binding nobody calls | R5; C8 left, a dead binding escapes and no program |
| C9: a line told and nothing refused | a feature filed for a later sitting, disagreement 5 |
| C10, two buffers of one C type | R2, a typedef for each role |
| N1, the array C only reads | R7 |
| N2, `contract_differs` | R6 |
| N3, the open doors | R1 |
| N4, a `va_list` in a callback | falls with `ptr` in a callback; no spelling is claimed |
| N5, a free reading | § The critic's free reading |
| N6, whose fault was 0 of 16 | 14 answers had no fault of their own: R1, R7, R8 |

## The resolution (provisional, author ratification pending)

*Conservative* is the narrower choice, for the author to take instead. Prior art is named where the historian marked it verified
and this session read the page again on 2026-12-24. Prices of the text are vendored tokens, by `heroes measure`.

### R1. `ptr` is `void *` and nothing else, wherever C hands the program a pointer

A parameter of a callback declared `ptr` over a typed pointer stays refused. **The same is refused at four doors that stood open on
the day it sat**: a result, a constant, a cell C writes through `@`, a field of a record or a union. At each a wrong
program built, exit 0, and printed 9 where the value was 5 or lost a write in silence; a `const void *` result and a function
pointer too, the last read as garbage or dead of a signal (the critic's runs and lane dt-ffi-names'). A **value** parameter declared
`ptr` stays accepted over any pointee: no typed pointer can reach it any more. Every one of the refused has a handle's spelling today,
some through one `typedef` in a header of the program's own, run. **What it breaks**, counted by the lane over the tree and Rebel:
32 results and constants, 12 cells, 9 fields; about 127 value parameters stand. Rebel 0.1.0, never published, is mended in place.
**The words** (+31): *"what a `ptr` parameter points at. Anywhere else, a callback included, `ptr` is `void *` alone, another pointer a
`cstr` or a handle."* **It overturns a ratified word**: *a parameter **or field** C takes NULL at is a `ptr`*, panel 269's, becomes *"a
parameter C takes NULL at is a `ptr`, a field a `ptr` or a handle"* (+8). Prior art: Zig, Rust. *Conservative*: the callback alone.

### R2. The handle is what is taught, once in the text and at the refusal

The refusal of a callback's pointer names the handle to write, `record <Name> tag <the header's word>`, and, where two parameters
point at one C type, **a typedef for each role**, without which a swapped body builds. It never offers `ptr` for a typed pointer.
The text shows one, `tag uint8_t` (+13), and the callback's sentence no longer lends it the two exceptions of a call (+5). That a handle by
value takes no `lent` is **left out**: +10, against a fix the compiler gives as certain, and a handle behind `@` does take it.
Prior art: Rust. *Conservative*: the text alone, the message as today.

### R3. design.md's sentence is corrected underneath, and there is no `c_long`

*A parameter has a spelling every leg shares* holds of a parameter by value and of no other. At five positions, what an `@` points
at, a counted array's elements, a field, a callback's parameter and its result, the header's own width is asked, and the class is
every C type whose width or sign the platform decides: `uint_fast32_t` is 32 bits on macOS and Windows and 64 on glibc. A
`static inline` function of the program's own header at a fixed width converts; one such header crossed all five on macOS, Linux
arm64 and Windows, unchanged. The note asks the type **under** a typedef (`uLongf`), says the class, names that repair, and never
proposes a width on the line above another. Prior art: Rust, .NET, for the fact alone. *Conservative*: the sentence, the note as today.

### R4. By values and not by widths

*"Where platforms differ on a C type (`long`, `wchar_t`), all accept a parameter whose type fits in each one's, and a result or a constant
whose type holds each one's: `i32` and `i64` for `long`, `u32` and `u64` for `unsigned long`; elsewhere, an `@` or a callback included, a
header of your own converts it"* (+91), and a result or a constant *may be any integer type that holds every value of C's* (+9),
where the text said *wider*. The dearest sentence, and what no reader of X had. Prior art: as R3. *Conservative*: the +9 alone.

### R5. The commands are named

*"`heroes build f.hero` writes its binary, and `heroes run f.hero` builds and runs it"* (+26), and *"When `heroes test`, `build` or
`run` compiles a module, clang checks..."* (+18). *Never at `heroes check`* is not written. A module of a package that no program
uses is checked by its own author's `heroes test` or by nobody. Prior art: none. *Conservative*: the second alone.

### R6. A handle's tag is held to one name in a package, not in a program

Two packages that each bind `sqlite3` stand in one program (3434). The key is the package and the tag, records with fields and the
two tables keyed by the word with it; inside one author's modules two are still refused, and the message says where the first
stands. Two types of one name are told apart: *expected `db.Db`, found `db.Db`* told nothing. **The same defect at two more doors**,
each two right packages refused together: `contract_differs` (the critic's) and `owned_freer_called` (the lane's). The text
(+10): *"no two handles of your own modules may name one tag but `void`, nor two records with fields"*. Prior art: none.
*Conservative*: the handle's tag alone.

### R7. The array C only reads

`source: [u8] counted_by n lent` is refused and no message named the repair, an `@`. The **message** is a defect of its own; the **clause**
enters: *"Where C writes several, or only reads them, `@md: [u8] counted_by N lent`, `@` either way"* (+12). The **form**, a counted
array lent as C's pointer to `const` with no copy, is filed as a feature for a later sitting. Prior art: none. *Conservative*: the message.

### R8. Two messages beside it

`ctx: ptr lent` is offered a `counted_by` a context does not have, and `heroes doc` takes a comment above a group for its first function's.
Both are defects of messages, filed apart. Prior art: none. *Conservative*: filed and not repaired in this round.

## What is written, what is being built, what it cost

- **The text**: `spec/heroes-spec.md`, **11,454 vendored to 11,661, +207**, the pairs above and one removal, the example *"`@n: u64` where it says
  `size_t *`"* (16). **The real count is owed at the merge**, where another lane's sums of § 1 move too. +207 is past `DELTA_GATE`: the commit names P1 to
  P13 and the removal. Nobody has read the page as it stands: Y read the pairs before R1, R4's values, R6 and R7.
- **design.md**: Part 7 item 10 and Part 8 item 19, each corrected underneath; the second's `@result: ptr` example is refused by R1.
- **The code**, lane dt-ffi-names: R1, R2's message, R3's note, R6, R7's message, R8. At 18:46 written in part, **not built and not
  committed**. Until it lands the compiler takes a typed `ptr` at the four doors, so R1's words and its refusal land together.
- **Found while the text was run, with that lane, unfiled**: a field `s: cstr` over `unsigned char *` passes `check` and stops `build`
  with an internal error.
- **Owed to the record**: the seats' folders as `278-reports/evidence.tar.xz`, not packed. **Unrun**: the one header across all
  five positions on Linux x86-64; a mask of ones on Windows; R6 and every refusal of R1, on any platform.

## What it overturns

| the ruling | whose | turned by |
|---|---|---|
| *a parameter or field C takes NULL at is a `ptr`*, in its field and its cell; the literal's note and fix with it | panel 269's R1 and R2, ratified by the author's *4a 5a* (decision 3206, for defect 3182) | R1 |
| *two records may not name one tag but `void`*, held over a whole program | § 13; panels 145, 153 and 170, by the compiler-engineer's reading | R6 |
| *a parameter has a spelling every leg shares* | design.md, corrected 2026-11-06 | R3 |

## Predictions to score

1. compiler-engineer, 3344: at the milestone's close no `.hero` under `rebel/` or `examples/` declares a C `long` at an `@` parameter.
2. compiler-engineer, 3345: *"both 3345 cases pass on the CI's three platforms with no platform's own branch in
   `compiler/emit/callback*.hero`, and those files read at most 2,450 by `wc -l`."* At the close, on R2's build and not its own.
3. compiler-engineer, 3346: the sentence needs no edit the day feature 974 lands.
4. compiler-engineer, 3434: the reproducer prints `true true`, `new_names_qualified` untouched, `tag_kinds.hero` at most 130 lines. At its commit.
5. ffi-pragmatist, 3344: on Windows the five positions build at `u32`/`i32` and not at `u64`/`i64`: **true**, by programs of the same
   shape. `un_door.hero` there prints `0 16 0 23 true`: unrun.
6. ffi-pragmatist, 3345: its six callbacks bind on Windows by handle with no trampoline: unrun.
7. ffi-pragmatist, 3346 and 3347: on Windows `check` 0, `test` and `build` 1 on a wrong binding; `i32` in and `i64` out, `u32` in and `u64`
   out build, `u64` in is refused: **true**, both by programs of the same shape.

## The decision

Drafted beside this page; the coordinator files it, and its address is added here. **The questions put to the author**, each with its
recommendation: (a) is panel 269's *or field* given up, as R1 asks? *Yes*. (b) Does R1 refuse at all four doors, programs that build today
included? *Yes*. (c) Does C's `long` stay without a name of its own? *Yes*.

## Author's verdict

**Pending** until 2026-12-25. The decision issue is https://github.com/heroes-lang/heroes/issues/3485. A yes ratifies R1 to R8, each ruling § What it overturns names, and the recommendations (a) to (c). What the author may turn:
any *Conservative* above.

**Ratified by the author's reading, 2026-12-25** (the coordinator's `date` read 23:19:04 as the answer was being applied), on decision 3485, in
the author's words, meant as: *yes to 3480, 3485, 3330 and to the disk*, given to the recommendations (a) to (c). So R1 to R8 stand as written.
(a) A field C takes NULL at is a `ptr` or a handle, and panel 269's *or field* is given up by name. (b) `ptr` over a typed pointer is refused
at all four doors, programs that build today included. (c) C's `long` has no name of its own.

## Corrected underneath, 2026-12-24 21:36: the ffi seat's script has run on Windows

69 programs on the Windows x86-64 box, clang 23.1.1, from 21:20 to 21:31; the table is at the end of
`278-reports/ffi-pragmatist.md`.

- *No seat ran Windows* stands for the sitting, and the seat's own programs have now run there.
- Prediction 5: **true** by the seat's own programs at the five positions, no longer by others of the same shape.
  `un_door.hero`'s `0 16 0 23 true` is still **unrun**: the box built no zlib, the script's fault.
- Prediction 6: **true** for `qsort`, `bsearch` and `sqlite3_exec`; **false as written for curl**, whose handle was never
  reached, its results `-> u32` over the enumeration `CURLcode` being refused where C holds one as an `int`; **unrun** for
  hash-sigs, its library not built; `nftw` has no header there.
- Prediction 7: **true** by the seat's own programs.
- R3's class holds one member more than it names: **an enumeration**, `int` on Windows and `unsigned int` on macOS and
  Linux. `int_fast16_t` is 16, 64 and 32 bits on macOS, Linux and Windows, and `off_t` is 32 bits on Windows alone.
