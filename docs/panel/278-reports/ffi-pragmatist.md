# Panel 278, the ffi-pragmatist's report

Begun 2026-12-24 17:09, this text written 2026-12-24 17:36 (`date`). My copy is
`.claude/worktrees/278-ffi-pragmatist`, detached at
`b0e2c43de`, its compiler `heroes 0.7.0`, `sources 3a9484ce711b0721` (`--version`). The programs are in that copy's
`build/ffi/`, which git ignores, so what a reader needs is printed here. Linux is arm64, a container from
`heroes-linux-arm64` (clang 22.1.8, glibc 2.41), its compiler made by clang from the C my copy's compiler writes of
itself, same key. **Every Windows cell is unrun**: the programs and one script stand in `C:/w/278-ffi` and wait for
the coordinator's word. I read the shared brief and this seat's, no other report, nothing of the blind run.

## Premises of the briefs found false, first

1. **"The body can hand it to a C function that writes"** (this seat's brief, point 4, of the handle over a `typedef
   const`): refused. The writer declared with the handle is `ffi_writable_parameter`; declared with `ptr`, the call is
   `type_mismatch` (`p5/`, macOS and Linux). The handle keeps `const`. It is `ptr` that drops it.
2. **"`hss_generate_private_key` itself binds with no shim"** is a fact of macOS. The same file is refused on Linux glibc,
   `ffi_parameter_type` at `lm` and `ots`: `param_set_t` is `uint_fast32_t`, 32 bits here and 64 there. The callback is
   not what fails; 3344 is. With `u64` it builds and runs there, and is refused here. So **the widths a platform decides
   are not `long`'s alone, and Linux and macOS disagree too**.
3. **"An `@` parameter prints" the note of `c_spellings.hero:144`**: only where the header writes `long` or `unsigned
long`
   itself. zlib writes `uLongf *` and hash-sigs `const param_set_t *`, and both draw *"`uLongf` has no name in this
   language yet — declare the parameter at its width and sign"*, with no word on platforms and no fix.
4. **The handle "has a spelling today"** holds for one module of a program. Two packages, or two modules, that each
   write `record Bytes tag uint8_t` refuse each other: `duplicate_tag` (below). Nobody had put two together.

## 3344, the width of a C `long` where C writes

- `verdict`: **approve** B1, with three amendments
- `section`: design.md Part 7 item 10; § 4.19; § 1.12
- `experiment`: 24 programs over one header, every position at both widths, and zlib's real `compressBound`, `compress2`
  and `uncompress` bound three ways. Clang and the compiler accept what the tables say.
- `argument`: B1 is true of every position I ran. It is too narrow: item 10 must say *a type whose width the platform
  decides*, since `uint_fast32_t` splits glibc from macOS in this tree's own signer. The answer a binder can follow is
  route (d), the package's own header. Route (e), `destLen: ptr`, must never be taught: a `ptr` cannot be the
  sibling of `counted_by` (`counted_by_shape`), so both buffers become raw addresses, and a wrong length is a heap
  overflow. Route (b) compiles, but its value has another range on each platform: a literal of 5,000,000,000 fits
  `c_ulong` on four targets and not on three. Route (c) breaks § 13's *"the place itself"*.
- `prediction`: on the box `p1`'s five positions build at `u32`/`i32` and are refused at `u64`/`i64`, and `un_door.hero`
  builds unchanged and prints `0 16 0 23 true`.
- `condition`: a ladder or closure program that needs such a position and cannot carry a header reopens (b).

**Is `uncompress` the item's falsifier?** By its letter no: zlib is on no rung of § 4.19's ladder and the compiler
inflates in
Heroes. The nearest I found is rung 4's own library, `curl_multi_timeout(CURLM *, long *)`, which is not variadic and
takes
`@milliseconds: i64` on macOS and Linux (run). The rung's program, a URL fetched, does not call it.

**The three amendments.** (1) The class, not `long`: *no shared spelling at an `@` parameter, a counted array, a field, a
callback's parameter or its result, of any type whose width the platform decides*. (2) The note names a repair that works.
Today's, *"declares the width it means there and converts at the call"*, followed to the letter at an `@` parameter
(`p9/advice.hero`), is refused on macOS and Linux. What a binder needs, and what I built from it (`p9/door.hero`,
prints 5):
*"no number type builds on both here: bind a `static inline` function of a header of your own, whose `uint64_t *` it
converts through an `unsigned long` of its own"*. (3) It is asked of the type under the typedef, or zlib never sees it.

**The package, three ways** (`p2/`, lines by `wc -l`; the `ptr` and header rows run on both systems):

| | `.hero` | header | what it keeps | length said wrong (4,096 over 23 bytes, 4,000 unpacked) |
|---|---|---|---|---|
| (d) a header of its own | 15 | 24 | `counted_by`, the width, a length past 32 bits told as `Z_BUF_ERROR` | the array is made 4,096 long, exit 0, right |
| (e) `destLen: ptr` | 54 | 0 | nothing: any pointee passes, both buffers are `calloc`'s | **SIGSEGV, exit 139**, macOS and Linux; `--sanitize` on macOS read exit 0, no report |
| (b) `c_ulong` | 16, by `un_u64.hero`'s | 0 | all of it | as (d), unbuilt |

(e) on Windows: C writes four bytes of eight zeroed ones and the machine is little-endian, so the value reads right:
**an inference**, the script runs it. (b)'s C, written by hand at all five positions (`p4/cword.c`), type-checks under
six targets here and musl arm64 in the container. In the program the value must become a `u64` before it is arithmetic
or a file's bytes, so (b) saves the
header and not the conversion. **(f) is worth building beside (d)**: the build already *tells* a `#warning` without
refusing (`.claude/rules/c-boundary.md`), and here the compiler has read `unsigned long` while accepting `u64`. Unbuilt.

## 3345, a callback's pointer

- `verdict`: **object** to B2 as worded; approve route (0) with its composition repaired
- `section`: design.md Part 8 item 19; § 4.19; § 1.12
- `experiment`: the six callbacks bound against their real headers by handle and by trampoline; route (a)'s thunks written
  by hand; two packages in one program.
- `argument`: B2 leaves `ptr` for any pointee as *an ease to weigh*. Weighed: it drops the one check that tells two
  pointers apart. A callback `(const struct in *, struct out *)` whose body swaps them builds under `ptr`, exits 0,
  prints 1 for 605, and writes 8 bytes into a 4-byte `const` struct in C's live frame. With handles it is two
  `type_mismatch` at `heroes check`. So (a) turns a compile error into memory corruption. But the handle as B2
  teaches it, `tag uint8_t`, is a name the whole program may hold once: two packages with one each cannot be built
  together. Teach a typedef of the package's own, or exempt a number's tag as `void` is.
- `prediction`: `hss_generate_private_key`, `qsort`, `bsearch`, `sqlite3_exec` and curl's write callback bind on
  Windows by
  handle with the headers of § The six and no trampoline.
- `condition`: (a) returns if a pointee keeps its identity in the program, which is a handle again. My objection falls
  when
  the taught form builds in two packages of one program.

**The swap** (`p11/`; under `ptr` through the trampoline (a) would generate):

```
function step(left: ptr, right: ptr) -> i32          function step(a: In, b: Out) -> i32
    out_set(p: left, v: in_n(right)...)                  out_set(p: a, v: in_n(b)...)
exit 0, prints 1; --sanitize: stack-buffer-overflow      error[type_mismatch]: expected `Out`, found `In`
```

The same with `nftw`'s own `const struct stat *` and `struct FTW *`: `ptr` prints a level of 213485 on macOS and 0 on
Linux,
exit 0 both; handles, two errors. **This is the case point 4 asks for**: a `ptr` result or argument was asked for by the
program, while here C lends an address inside its own running frame. In kind `const` is lost at all three doors; in
consequence the callback's is the worst I could build. For the result door, `ro_get() -> ptr` then `memset` exits 0 at
`-O2` and changes nothing, silently.

**Panel 112's hazard, open today?** Not through the handle. One path is C's own: `memchr(p: CByte, ...) -> ptr` gives the
`const` address back without `const`, and writing through it dies of SIGBUS (macOS) or SIGSEGV (Linux).

**The composition defect, unfiled** (`gh issue list --search duplicate_tag` shows none):
`compiler/check/tag_kinds.hero:67`
exempts `void` *"and no other word, because every other tag is a name the author can vary"*. `uint8_t` is not. Run with
two `path` packages: `tag uint8_t` in each, `duplicate_tag`; **`tag sqlite3` in each, `duplicate_tag` too**; `tag
kc_byte` and
`tag kd_byte`, each package's own `typedef uint8_t`, builds and prints `7 7`. A correct program refused, so `blocking`
by the rule of its class, and wider than this
sitting; I filed nothing. Exempting a tag that names a number loses nothing `void` did not (unbuilt).

### The six, route by route

What the author writes beside the `.hero` file, in lines of header (`wc -l`). Route (a) needs none, except curl's door.

| binding | (0) handle | (b) (a), `const` refused | (d) trampoline | (e) `@b: u8` |
|---|---|---|---|---|
| `hss_generate_private_key` | 0 | as (a) | 9 | no: 72 bytes, the mark is one element |
| `qsort`, `bsearch` | 3, one typedef | refused, both | 11, and a `_Thread_local` cell | no: `const void`, no width |
| `sqlite3_exec` | 4, a typedef and a column reader | as (a) | 6 | no: an array of strings |
| `nftw` | 9, a typedef and two readers | refused | 15, and a `_Thread_local` cell | yes, both pointers are one struct: unbuilt |
| curl's write callback | 8, the door | as (a) | 14 | no: a buffer |

- **(d) is dearest where C passes no context**: `qsort`, `bsearch` and `nftw` give the trampoline no argument to find the
  program's function in, so it waits in a thread's cell. A typedef needs none of that.
- **`sqlite3_exec` with "one typedef" only counts rows.** Reading a column needs a reader in the header, under `ptr` too.
- **Does C call exactly the type it names?** Under (0) yes: the emitted callback is written in the header's words
  (`_Bool (*)(uint8_t *, unsigned long, void *)`). Under (a), my thunks for all six compiled with the build's own
  flags and
  ran under `-fsanitize=undefined,function` on Linux with no report; the control, a cast and no thunk, was reported.
  So (a) is sound C. What it loses is the program's side.
- **The tree's 54-line `hss_shim.h` does not go away**: it also carries the state's path, as the shared brief says.

**Is the specification already allowing `ptr` here?** By its letter yes, and `i16` against `int` too. Both exceptions
exist
because C converts at a call, and nothing converts inside a function type. So the text is what is wrong: *"its parameters
follow the same rule **without its two exceptions**"*. That sentence repairs both halves.

## 3346, which commands ask clang

- `verdict`: **approve** B3, with *of the modules compiled*
- `section`: design.md § 4.17
- `experiment`: a header's `int bad_one(void)` bound `-> cstr`, five programs under six commands, and a package.
- `argument`: *"at `heroes build`, `run` and `test`, never at `heroes check`"* is true of a group no function reaches,
  and of
  a module compiled through two others. It is false by omission of a package: a module the program does not `use` is
  checked by none of its commands, exit 0, and that is the package's author's to test. Name what is compiled. The
  sentence alone leaves `heroes check` silent on a wrong binding, where this project's thesis says a wrong signature is a
  compile error, so one line from `check` on a file holding a group is worth more than the sentence and does not
  exclude it.
- `prediction`: on Windows `check` exits 0 and `test` and `build` exit 1 on `p7/unreached_all.hero`.
- `condition`: feature 974 landing, or `check` running clang, makes the sentence false.

| `p7/` | `check`, `doc` | `test` | `build`, `run` | `build --emit-c` |
|---|---|---|---|---|
| the binding never called; the whole group never called | 0 | 1 | 1 | 1 |
| a module with no `main`, no `test`; one that uses it | 0 | 1 | 1, `no_entry_point` | 1 |
| a program two modules above it | 0 | 1 | 1 | 1 |
| a program using the package's bad module | 0 | 1 | 1 | 1 |
| a program using **another** module of that package | 0 | **0** | **0** | **0** |

`heroes add --path` and `heroes fetch` over the bad package: exit 0 both, and no word on the binding.
`build --dump-ir` stops before clang, exit 0: too small for the text.

## 3347, what to write for C's `long`

- `verdict`: **approve** B4, in the general form below
- `section`: design.md Part 7 item 10; § 1.6
- `experiment`: results, constants and value parameters at both widths; seven other C types behind `@`.
- `argument`: the short drafts are true and teach one type. On two systems three other types already split:
  `uint_fast32_t` and
  `int_fast16_t` by width, `wchar_t` by sign. The rule under them
  is one: a value parameter takes the narrowest width, a result or a constant the widest, and anywhere else a header of
  one's own converts. Every draft that lists the other positions leaves out the counted array and the callback's
  result; *anywhere else* lists none and misses none.
- `prediction`: on Windows `w_neg(n: i32) -> i64` and `w_twice(n: u32) -> u64` build and print 4 and 8, and `n: u64`
  is refused.
- `condition`: any of those two refused on the box, and the sentence is false.

**Is the narrow width a good binding?** (shared brief, § 6.7.) It fails loudly: `to_u32()` is a `T?`, and
5,000,000,000 through
`.must()` aborts with `does_not_fit`, exit 134 (`p9/past.hero`). Nothing is truncated. For sizes a header is still better.

| behind `@` (`p8/`) | macOS arm64 | Linux arm64 | Windows |
|---|---|---|---|
| `size_t`, `time_t`, `char` | `u64`, `i64`, `i8` | the same | unrun |
| `wchar_t` | `i32` | `u32` | unrun |
| `uint_fast32_t` | `u32` | `u64` | unrun |
| `int_fast16_t` | `i16` | `i64` | unrun |
| `off_t` | `i64` | `i64` | unrun |

## The words I would put to the vote

Vendored `maximum` over my copy's text, a lower bound and never the price: 83, 46 and 22 alone, **151 together**
(`tok/t2.py`).

- 3347, after *what a `ptr` points at*: *Where the platform decides a C type's width (`long` is 32 bits on Windows, 64
  elsewhere), a parameter takes the narrowest and a result or a constant the widest, `i32` and `i64` for `long`, `u32` and
  `u64` for `unsigned long`; anywhere else no one spelling builds on both, and a header of your own converts it.*
- 3345: *its parameters follow the same rule without its two exceptions, `ptr` being `void *` alone and any other
  pointer a
  `cstr` or a handle, `record Key tag key_byte` over your header's `typedef unsigned char key_byte;`, with neither mark,*
- 3346: *At `heroes build`, `run` and `test`, never at `heroes check`, clang checks every result type, constant and record
  field of the modules compiled against that header*

## Each binding by platform

**run** means built and executed, its output read. **refused** means the compiler was run and said no, as it should.
macOS is arm64 with Apple's clang; *san* is `--sanitize`, the C libraries themselves not instrumented.

| binding | macOS | macOS san | Linux arm64 | Linux san | Windows x86-64 |
|---|---|---|---|---|---|
| `@`, counted array, field, callback parameter: `u64`; callback result: `i64` | run | run | run | run | unrun; type-checked: refused |
| the same at `u32`, `i32` | refused | not asked | refused | not asked | unrun; type-checked: builds |
| `w_twice(n: u32) -> u64`, `w_neg(n: i32) -> i64` | run | unrun | run | unrun | unrun |
| `w_twice(n: u64)`, `w_neg(n: i64)` | run | unrun | run | unrun | unrun |
| constants, `i64` over `5L`, `u64` over `5UL` | run | unrun | run | unrun | unrun |
| `w_set(n: ptr)`, eight zeroed bytes | run | run | run | run | unrun |
| zlib, `@destLen: u64` | run | run | run | run | unrun |
| zlib, `@destLen: u32` | refused | not asked | refused | not asked | unrun |
| zlib, a header of its own | run | run | run | run | unrun |
| zlib, `destLen: ptr` | run | run | run | run | unrun |
| `curl_multi_timeout`, `@: i64` | run | unrun | run | unrun | unrun |
| `hss_generate_private_key`, handle, `@lm: u32` | run | run | **refused** | not asked | unrun |
| the same, `@lm: u64` | refused | not asked | run | run | unrun |
| `qsort`, `bsearch`, handle | run | run | run | run | unrun |
| `sqlite3_exec`, handle | run | run | run | run | unrun |
| `nftw`, handle | run | run | run | run | no `ftw.h` in the C library: unrun |
| curl's write callback, door and handle | run | run | run | run | unrun |
| the trampolines of (d), all six | run | unrun | run | unrun | unrun, `nftw` aside |
| (a)'s thunks by hand, all six | run | run, `undefined,function` | run | run, `undefined,function` | unrun, four of six |
| (b)'s C by hand | type-checked | - | type-checked | - | type-checked |
| two packages, one tag | refused | - | unrun | - | unrun |

macOS and Linux agree on every row but `param_set_t`'s. Linux x86-64 and musl: unrun. (b) was type-checked for musl
arm64 in the container; Apple's clang has no musl headers and could not ask for x86-64.

## Windows, prepared and not started

`C:/w/278-ffi/run-win.sh`, one command, writes only under its folder and leaves `results.txt`. It builds zlib 1.3.1 and
hash-sigs (with upstream's `hss_thread_single.c`, there being no `pthread.h`) from source, uses the box's vcpkg
SQLite by reading it, and calls Git's own `libcurl-4.dll` through an import library made in the container. Then 69
programs,
14 of them again under `--sanitize`, 3346's verbs, and the text of the notes. **Six to ten minutes is an estimate from
this Mac's CPU time, not a measurement.** It settles: the five positions; the portable parameter, result and constant;
whether (e) reads four bytes right; five of the six callbacks; `off_t`, `wchar_t` and the fast types.

## Commands

The compiler is `./heroes` of my copy, under `noexc`.

| command | exit |
|---|---|
| `./heroes build compiler/main.hero --emit-c > build/ffi/heroes.c`, in build slot 2, released | 0 |
| `mac.sh out-mac 3 '' p1/*.hero` and so for `p2` to `p11`: `heroes build <f> -o <b> --include <dir>`, then the binary | each program's own, in the tables |
| the same with `--sanitize` (`out-mac-san`), and the six callbacks with `-O0` (`out-mac-O0`) | 0 each, but `p11/ptr_swap` 134 |
| `clang <the build's flags> -O2 -fsanitize=undefined,function p4/routes.c ...`, then `./routes` | macOS 0, 0; Linux 0, 0 |
| the control `p4/wrong.c` under `-fsanitize=function` | macOS 0 and silent; Linux 0 and reported |
| `clang -target <t> -ffreestanding -fsyntax-only p4/cword.c`, alone and with `-DASK=uint64_t`, `uint32_t`, `-DBIG` | six targets 0 alone; musl x86-64 1, no `stddef.h` |
| `docker run -d --name 278-ffi ... heroes-linux-arm64:latest sleep infinity`, `sh lin.sh` in it | 0 |
| `docker rm -f 278-ffi` | 0 |
| `heroes check`, `doc`, `test`, `build`, `run`, `--emit-c`, `--dump-ir` over `p7/` | the table of 3346 |
| `heroes check` over the swaps: `p11/handle_swap`, `p6/nftw_h_swapped`; `p11/ptr_swap`, `p6/walk_d_swapped` | 1, 1; 0, 0 |
| `heroes add --path ../pk`, `heroes fetch` | 0, 0 |
| `gh issue list --state all --search duplicate_tag` | 0 |
| `python3 -I build/ffi/tok/t2.py` | 0 |
| `scp` of the kit to the box, `tar xzf` there | 0 |

Two mistakes of mine, for the record: a type-check loop wrote its output to one file in `/tmp`, which I removed at once;
and my first `hss` runs on Linux were refused `shadowed_header`, since hash-sigs' `endian.h` stands in for glibc's
when its
whole folder is on `--include`. The rows above use a folder of its four public headers. The signer's own documented
flags name the whole folder, so its `lms.hero` would meet that refusal on Linux: an inference, unrun.


## Corrected underneath, 2026-12-24 21:36: the script has run on Windows

`run-win.sh` ran on the box from 21:20 to 21:31, 644 seconds against the *six to ten minutes* estimated above: Windows
x86-64, clang 23.1.1, the same compiler, `sources 3a9484ce711b0721`. Of its 69 programs eight say nothing of a binding:
seven stopped at `ffi_missing_library` and `nftw` at `ffi_missing_header`. The two libraries were never made, because the
box's shell took `llvm-lib /nologo` for a path; the script is at fault, and zlib and hash-sigs stay **unrun**.

| binding | Windows x86-64, **run** |
|---|---|
| `@`, counted array, field, callback parameter `u64`; callback result `i64` | refused, all five |
| the same at `u32`, `i32` | run: 5; 10 11 12; 1 2 3; 8; 4. The same under `--sanitize` |
| `w_twice(n: u32) -> u64`, `w_neg(n: i32) -> i64` | run: 8, 4 |
| `w_twice(n: u64)`, `w_neg(n: i64)` | refused, both |
| constants, `i64` over `5L`, `u64` over `5UL` | run, and at `i32` and `u32` too |
| `w_set(n: ptr)`, eight zeroed bytes | run: 5, so four bytes of eight read right there, for this header |
| zlib, `@destLen: u64` | refused at both functions, before any library |
| zlib, `@destLen: u32`; a header of its own; `destLen: ptr` | **unrun**, no library |
| `curl_multi_timeout`, `@: i64` | refused; at `i32` it runs, `0 -1` |
| `hss_generate_private_key`, handle, `@lm: u32`; `u64` | **unrun**, no library; refused |
| `qsort`, `bsearch`, handle | run: `10 20 30`; `true true` |
| `sqlite3_exec`, handle | run, both rows |
| `nftw` | no `ftw.h`, as written above |
| curl's write callback, door and handle | **refused**, and not for the callback: three results `-> u32` over `CURLcode` |
| the trampolines of (d) | `qsort`'s and `sqlite3_exec`'s run; curl's refused at its result, hash-sigs' unrun |
| (a)'s thunks by hand | not linked, `hss.lib` missing: **unrun** |

| behind `@` (`p8/`) | Windows |
|---|---|
| `size_t`, `time_t`, `char` | `u64`, `i64`, `i8`, as elsewhere |
| `wchar_t` | `u16`: `i32` and `u32` refused |
| `uint_fast32_t` | `u32` |
| `int_fast16_t` | `i32`: `i16` and `i64` refused, so three platforms have three widths |
| `off_t` | `i32`: `i64` refused |

- **What it adds.** An enumeration is one of the types a platform decides: C's `enum` with no negative value is an `int`
  on Windows and an `unsigned int` on macOS and Linux (`(enum e)-1 < 0`, asked of the box's clang and this Mac's), so
  `-> u32` over `CURLcode` builds on two platforms and is refused on the third. `i64` holds both.
- **The predictions.** 3344's holds in every cell that ran. 3346's holds: `check` 0, `test` and `build` 1 on
  `unreached_all.hero`. 3347's holds: 8 and 4, and `u64` in is refused. 3345's holds for `qsort`, `bsearch` and
  `sqlite3_exec`; **curl's binding as this seat wrote it does not build there**, and hash-sigs' is unrun.
- **The laundered `const`** (`p5/launder.hero`) dies there too, exit 139 as on Linux, where macOS reads 138, and prints
  nothing, three runs of three: the sentence `runtime/parts/stack.c`'s filter of last resort holds for an access
  violation (defect 3180, *unrun on the box* by its own comment) does not come. Why is not known.
- `p9/past.hero` stops with the same words, `does_not_fit`, and the box's shell reads its exit as 127 where macOS reads 134.
