# Report: zmini against the Heroes specification

## answer

### 1. The package files

I'd ship five files: `zmini.hero`, two C headers of my own (`zmini_z.h` and `zmini_blocks.h`), `README.md` and `CHANGELOG.md`. I'd write no manifest, because the spec defines none for a package (see choice points C14 and C15).

I need my own headers because the spec rules out binding parts of these C signatures directly: "a field, an out-parameter, an array, or a callback's parameter or result of either has no one width, and a header of your own converts it". Two things fall under that rule:
- `uLongf *` is an out-parameter of `unsigned long`.
- `unsigned long size` is a callback's parameter.

There is also a second reason, for the callback. A Heroes callback has no way to keep a count:
- there are no mutable globals and no anonymous functions;
- `ptr` is opaque;
- a mailbox is barred from a callback's parameters.

So the counting has to happen in C.

**`zmini_z.h`**
```c
#ifndef ZMINI_Z_H
#define ZMINI_Z_H

#include <limits.h>
#include <stdint.h>
#include <zlib.h>

/* Fixed-width wrappers over zlib: uLong is 32 bits on Windows, 64 elsewhere. */

#define ZMINI_TOO_LARGE (-100)

static inline uint64_t zmini_bound(uint64_t source_len) {
    if (source_len > (uint64_t)ULONG_MAX) return 0;
    uLong b = compressBound((uLong)source_len);
    if ((uint64_t)b < source_len) return 0; /* wrapped */
    return (uint64_t)b;
}

static inline int zmini_compress(unsigned char *dest, uint64_t dest_cap, uint64_t *dest_len,
                                 const unsigned char *source, uint64_t source_len, int level) {
    if (source_len > (uint64_t)ULONG_MAX) return ZMINI_TOO_LARGE;
    uLongf n = dest_cap > (uint64_t)ULONG_MAX ? (uLongf)ULONG_MAX : (uLongf)dest_cap;
    int r = compress2(dest, &n, source, (uLong)source_len, level);
    *dest_len = (uint64_t)n;
    return r;
}

static inline int zmini_uncompress(unsigned char *dest, uint64_t dest_cap, uint64_t *dest_len,
                                   const unsigned char *source, uint64_t source_len) {
    if (source_len > (uint64_t)ULONG_MAX) return ZMINI_TOO_LARGE;
    uLongf n = dest_cap > (uint64_t)ULONG_MAX ? (uLongf)ULONG_MAX : (uLongf)dest_cap;
    int r = uncompress(dest, &n, source, (uLong)source_len);
    *dest_len = (uint64_t)n;
    return r;
}

#endif
```

**`zmini_blocks.h`**
```c
#ifndef ZMINI_BLOCKS_H
#define ZMINI_BLOCKS_H

#include <stdint.h>
#include <blocks.h>

/* The callback each_block wants, at C's own widths; it counts into *ctx. */
static inline int zmini_count_one(unsigned char *block, unsigned long size, void *ctx) {
    (void)block;
    (void)size;
    *(uint64_t *)ctx += 1;
    return 0;
}

static inline uint64_t zmini_count_blocks(void) {
    uint64_t n = 0;
    (void)each_block(zmini_count_one, &n); /* its int answer is not documented */
    return n;
}

#endif
```

**`zmini.hero`**
```
## C bindings

extern "zmini_z.h" link "z"
    constant Z_OK: i64
    constant Z_BUF_ERROR: i64
    constant Z_MEM_ERROR: i64
    constant Z_DATA_ERROR: i64
    constant ZMINI_TOO_LARGE: i64
    function zmini_bound(source_len: u64) -> u64
    function zmini_compress(@dest: [u8] counted_by dest_cap lent, dest_cap: u64, @dest_len: u64 lent, source: [u8] counted_by source_len lent, source_len: u64, level: i32) -> i64
    function zmini_uncompress(@dest: [u8] counted_by dest_cap lent, dest_cap: u64, @dest_len: u64 lent, source: [u8] counted_by source_len lent, source_len: u64) -> i64

extern "zmini_blocks.h" link "blocks"
    function zmini_count_blocks() -> u64

## Compression

# Compresses bytes with zlib.
#
# - `data`: the bytes to compress.
# - `level`: zlib's level, 0 (none) to 9 (smallest), or -1 for zlib's default.
function compress(data: [u8], level: i32) -> [u8]?
    if level < -1 || level > 9
        return fail(code: "bad_level", msg: f"level {level} is not -1 to 9")
    source_len = to_u64(data.len())?
    bound = zmini_bound(source_len)
    if bound == 0
        return fail(code: "too_large", msg: "input too large for zlib on this platform")
    out: [u8] @= []
    out_len: u64 @= 0
    code = zmini_compress(dest: @out, dest_cap: bound, dest_len: @out_len, source: data, source_len: source_len, level: level)
    if code == ZMINI_TOO_LARGE
        return fail(code: "too_large", msg: "input too large for zlib on this platform")
    if code == Z_MEM_ERROR
        return fail(code: "out_of_memory", msg: "zlib ran out of memory")
    if code != Z_OK
        return fail(code: "compress_failed", msg: f"zlib compress2 answered {code}")
    n = to_i64(out_len)?
    return ok(out.slice(from: 0, to: n))

# Decompresses zlib data whose decompressed size is at most a given number of bytes.
#
# - `data`: the compressed bytes, as `compress` gives them.
# - `size`: the most bytes the decompressed data may hold.
function decompress(data: [u8], size: i64) -> [u8]?
    if size < 0
        return fail(code: "bad_size", msg: f"size {size} is negative")
    cap = to_u64(size)?
    source_len = to_u64(data.len())?
    out: [u8] @= []
    out_len: u64 @= 0
    code = zmini_uncompress(dest: @out, dest_cap: cap, dest_len: @out_len, source: data, source_len: source_len)
    if code == ZMINI_TOO_LARGE
        return fail(code: "too_large", msg: "input too large for zlib on this platform")
    if code == Z_BUF_ERROR
        return fail(code: "too_small", msg: f"output exceeds {size} bytes, or the input is truncated")
    if code == Z_DATA_ERROR
        return fail(code: "corrupt", msg: "input is not valid zlib data")
    if code == Z_MEM_ERROR
        return fail(code: "out_of_memory", msg: "zlib ran out of memory")
    if code != Z_OK
        return fail(code: "decompress_failed", msg: f"zlib uncompress answered {code}")
    n = to_i64(out_len)?
    return ok(out.slice(from: 0, to: n))

## Blocks

# Answers how many blocks the blocks library holds.
function block_count() -> u64
    return zmini_count_blocks()

## Tests

# Compressing then decompressing gives back the same bytes.
test "compress: round trip"
    data: [u8] = [104, 101, 114, 111, 101, 115, 104, 101, 114, 111, 101, 115]
    packed = compress(data: data, level: 9).must()
    assert decompress(data: packed, size: 12).must() == data

test "compress: empty input round-trips"
    data: [u8] = []
    packed = compress(data: data, level: -1).must()
    assert decompress(data: packed, size: 0).must() == data

test "compress refuses a bad level"
    data: [u8] = [1, 2, 3]
    assert compress(data: data, level: 10).is_err()

test "decompress refuses junk"
    junk: [u8] = [1, 2, 3, 4, 5]
    assert decompress(data: junk, size: 100).is_err()

test "decompress refuses an output larger than size"
    data: [u8] = [7, 7, 7, 7, 7, 7, 7, 7]
    packed = compress(data: data, level: 6).must()
    assert decompress(data: packed, size: 4).is_err()

test "block_count is stable"
    assert block_count() == block_count()
```

**`README.md`** (one paragraph): zmini needs zlib (`-lz`) and `libblocks` installed with their headers. `zmini_z.h` and `zmini_blocks.h` must sit beside `zmini.hero`. `decompress` needs an upper bound on the output size.

**`CHANGELOG.md`**: `1.0.0 — first release.`

### 2. Commands before publishing 1.0.0, in order

1. **`heroes check zmini.hero`**
   - Checks: syntax, types, unused bindings, named arguments and the other language rules, without clang.
   - Rests on the only sentence that names it: "At `heroes build`, `run` and `test`, never at `heroes check`, clang checks every result type…". No sentence says what `check` itself checks.
2. **`heroes doc zmini.hero`**
   - Checks: each documented declaration's comment names every parameter once, in order. It also prints the examples, and I'd read them over.
   - Rests on: "`heroes doc` prints a module's declarations, what documents them and their examples, and refuses a comment whose lines do not name each parameter once, in order."
3. **`heroes test zmini.hero`**, on macOS, Linux and Windows
   - Checks: clang compares my results and constants against my headers, then the tests run. The round trip exercises the out-parameter widths.
   - Rests on: "At `heroes build`, `run` and `test`, … clang checks every result type, constant and record field against that header"; "`test` blocks run only when asked for"; and, for running it on each OS, "To build on every platform, C's `long` is `i32` as a parameter and `i64` as a result…".
   - No sentence says whether `heroes test` accepts a module without `main` ("the file you compile holds `function main()`").
4. **`heroes run count.hero`** from a scratch program whose `heroes.toml` has a `path` entry pointing at the package, on each OS
   - Checks: the package resolves as a dependency, its headers are found from the consumer's directory, and `link` works.
   - Rests on: "…or by a local `path` alone, which nothing verifies". No sentence says how a package's own header is found.
5. **Publishing.** No sentence names a publish command, how a package declares its name or its version 1.0.0, or how the `sum` is made. I would run the index's own tool, which the spec does not name.

### 3. `count.hero` and the commands to run it

```
use <zmini>/zmini

function main()
    print(zmini.block_count())
```

1. **`heroes add zmini`**
   - Does: writes `[dependencies.zmini]` into `heroes.toml` beside `count.hero`, with its version and `sum`.
   - Rests on: "`heroes add json` writes that entry". No sentence says whether it picks the latest version, so if needed I'd check that it pinned 1.0.0.
2. **`heroes run count.hero`**
   - Does: builds and runs the program, which prints the number.
   - Rests on: "`heroes build f.hero` writes its binary, and `heroes run f.hero` builds and runs it."
   - Linking `z` and `blocks` happens through the group's `link`: "A group names its header, and `link` a library when the symbols need one."
   - Optionally I'd run `heroes check count.hero` first; same sentence as item 2.1.

### 4. Why each type in each `extern`

**Overall approach**
- I bind wrappers, not zlib or `each_block` directly. The `uLongf *` out-parameter and the callback's `unsigned long size` "have no one width" ("a header of your own converts it").
- So my header uses `uint64_t`, which has one width.
- I keep that header's own types: "A **parameter** … declared at the header's own width and sign".

**zlib group**
- **`Z_OK`, `Z_BUF_ERROR`, `Z_MEM_ERROR`, `Z_DATA_ERROR`, `ZMINI_TOO_LARGE` as `i64`**: "a result or a constant may be any integer type that holds every value of C's type". `i64` matches the results, so I can compare them directly; there are no implicit conversions.
- **`zmini_bound(source_len: u64) -> u64`**: `uint64_t` in, `uint64_t` out. If I had bound `compressBound` directly, the spec's rule would make it `u32` in and `u64` out, which caps every input at 4 GiB on every OS.
- **`@dest: [u8] counted_by dest_cap lent`**:
  - C writes several bytes, so I follow the spec's form `@md: [u8] counted_by N lent`.
  - `u8` because the type is `unsigned char`.
  - `dest_cap` is the sibling that tells C how many, which the original `uLongf *destLen` cannot be.
  - `lent` because zlib keeps nothing.
- **`dest_cap: u64`**: `uint64_t`.
- **`@dest_len: u64 lent`**: an out-parameter is `@`, and "what it points at is ONE element, held to the same width and sign". `lent` because zlib doesn't keep it.
- **`source: [u8] counted_by source_len lent`**: `const unsigned char *` is read-only, so no `@` (see choice point C3).
- **`source_len: u64`**: `uint64_t`.
- **`level: i32`**: "`i32` where C says int".
- **The `-> i64` results**: C `int`, and `i64` holds every value.

**blocks group**
- **`zmini_count_blocks() -> u64`**: C returns `uint64_t`, and only `u64` holds every value.
- The real callback `int (*)(unsigned char *, unsigned long, void *)` stays in C. If it were bound in Heroes, its `unsigned char *` would be a handle `record … tag uint8_t`, its `void *` a `ptr`, and its `unsigned long` has no legal type.

## verdict

**object**

## choice_points

- **C1. Wrapping `uLongf *` and the callback in my own header.** The spec decided this, by the "no one width" sentence.
  - Other choice: `@dest_len: u64` against `uLongf *`.
  - Effect: clang would refuse it on Windows (a 32-bit target) at build/test, but not at `check`. It would work unnoticed on macOS and Linux until a Windows build.
- **C2. Wrappers as `static inline` functions in a header** (I decided).
  - The spec never says a group may bind a header-only function, and there is no way to ship a `.c` file.
  - Other choice: a separate C library, which nothing builds.
  - Effect: if it's refused, the build says so; it would not go unnoticed.
- **C3. A read-only array as `source: [u8] counted_by n lent` without `@`** (I decided).
  - The spec only describes the `@` form, "where C writes several".
  - Other choice: `@source`, which forces callers into a mutable cell and lets C write.
  - Effect: a wrong grammar use is refused at compile time. A copy-in semantics would be silent but harmless.
- **C4. Counting in C rather than in a Heroes callback** (I decided, forced by the absence of state).
  - Other choice: a Heroes callback plus a C "bump" helper reached through `ctx: ptr` and a record lent with `@`.
  - Effect: that route works if `f.ptr()` and lends allow it, but no sentence confirms a lend survives into callbacks C makes.
- **C5. Ignoring `each_block`'s `int` result** (I decided; the task doesn't define it). If it carries errors, they go unnoticed.
- **C6. `uint64_t` in the wrappers, with range checks and clamping on Windows** (I decided).
  - Other choice: `uint32_t` everywhere, which is uniform but caps inputs at 4 GiB.
  - Effect: either works. Leaving out the checks would truncate silently on Windows.
- **C7. Results and constants as `i64` rather than `i32`.** The spec allowed both. Either compiles; mixing them is refused by "no implicit conversions".
- **C8. `@dest_len … lent` and `@dest … lent`** (I decided whether `lent` applies to a scalar out-parameter).
  - Other choice: no `lent`, meaning C may keep the place.
  - Effect: probably accepted silently either way.
- **C9. Starting the output with `[]` so C gets "the array's own then zeros".** The spec decided this.
  - Other choice: building `bound` zeros by hand, which costs extra but is correct.
- **C10. The type of `len()`** (I decided; the spec never states it). I assumed `i64` and converted with `to_u64(...)?`. A wrong guess is refused by the type checker.
- **C11. No `layer`.** The spec decided this; neither header touches `hero_`. Adding it wrongly would be refused ("no other group may").
- **C12. `link "z"` rather than `pkgconfig "zlib"`** (the task decided).
  - On Windows the library is often `zlib`/`zlib1`. A wrong name is refused at link, but only on that OS.
- **C13. How the consumer's build finds my headers** (I decided by putting them beside `zmini.hero`; the spec is silent). A wrong layout is refused by clang at build, never at `check`.
- **C14. Package manifest, name, version 1.0.0** (I decided to write none; the spec is silent). That may be wrong, and only the index would say so.
- **C15. Publish command** (the spec names none). I left it unnamed.
- **C16. `heroes test` on a module with no `main`** (I decided; the spec is unclear). If it's refused, it's loud.
- **C17. The `decompress` API taking a caller's size bound** (I decided; zlib requires it). Any other API, such as growing and retrying, also works.
- **C18. `block_count() -> u64` rather than `i64`** (I decided). `print` takes either, so nothing would notice.
- **C19. Doc comments and example tests.** The format is set by spec; I decided which to document. A malformed comment is refused by `heroes doc`.

## argument

The spec is precise and decisive where it matters most: `unsigned long` widths, the rule that out-parameters and callback parameters need "a header of your own", and the `counted_by` form for C-written buffers. A careful reader gets the ABI right. But it never says how such a header ships with a package or is found. It never says whether header-only `static inline` functions bind, how a read-only array is passed, or how a callback can keep state. It is also silent on how a package declares its version, how it is published, and whether `heroes test` needs `main`. These aren't edge cases for this task: half the work rests on them. A model is left to guess, mostly loudly (clang, the linker), but the Windows width trap shows up only on Windows. Object.

## prediction

Among models given these files:
- ≥60% will bind `uLongf *` directly as `@…: u64` or `u32` rather than through their own header.
- ≤35% will route the out-parameter and the callback through a header of their own, as I did.
- ≤25% will count the blocks in C.
- ≥80% will name a publish command or a manifest the spec does not contain.
- ≥90% will list `heroes check`, `heroes test` and `heroes doc` before publishing.

## condition

I'd move to **approve** if a run shows the following:
- my files build and pass `heroes test` on all three OSes as written, with the headers resolved beside the module and the `static inline` wrappers bound;
- and ≥70% of fresh models produce the own-header solution without invented commands.

I'd move to **veto** if the toolchain refuses non-`@` `counted_by` arrays, or `static inline` bindings, with no alternative the spec mentions, since then the spec's own advice is impossible to follow.

## context

Nothing beyond `brief.md`, `spec.md` and `task.md` reached my context: no other files, project rules, memory or documents. Only my general instructions as a coding agent did.