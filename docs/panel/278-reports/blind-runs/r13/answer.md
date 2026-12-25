## answer

**1. The package files**

The specification forces one design decision. §13 says: "C's `long` is `i32` as a parameter and `i64` as a result or a constant, and `unsigned long` is `u32` and `u64`; a field, an out-parameter, an array, or a callback's parameter or result of either has no one width, and a header of your own converts it." That rules out binding `compress2`'s and `uncompress`'s `uLongf *` directly, and also the callback's `unsigned long size`. Each group therefore names a header the package writes itself. That header includes the real one and gives each value one width.

The callback in `blocks.h` can't count in Heroes either. Heroes has no mutable globals and no closures, and it can't write through a `ptr` ctx. So the counting callback is written in C.

There are three files at the package root. The specification names no publishing manifest, so I add none.

`zmini_z.h`
```c
#ifndef ZMINI_Z_H
#define ZMINI_Z_H
/* zlib with one width on every platform: uLong is 32 bits on Windows, 64 elsewhere. */
#include <limits.h>
#include <stdint.h>
#include <zlib.h>

#define ZMINI_TOO_LARGE (-100)

static inline int zmini_compress2(unsigned char *dest, uint64_t *dest_len,
                                  const unsigned char *source, uint64_t source_len, int level)
{
    if (source_len > ULONG_MAX) return ZMINI_TOO_LARGE;
    uLongf n = *dest_len > ULONG_MAX ? ULONG_MAX : (uLongf)*dest_len;
    int rc = compress2(dest, &n, source, (uLong)source_len, level);
    *dest_len = (uint64_t)n;
    return rc;
}

static inline int zmini_uncompress(unsigned char *dest, uint64_t *dest_len,
                                   const unsigned char *source, uint64_t source_len)
{
    if (source_len > ULONG_MAX) return ZMINI_TOO_LARGE;
    uLongf n = *dest_len > ULONG_MAX ? ULONG_MAX : (uLongf)*dest_len;
    int rc = uncompress(dest, &n, source, (uLong)source_len);
    *dest_len = (uint64_t)n;
    return rc;
}
#endif
```

`zmini_blocks.h`
```c
#ifndef ZMINI_BLOCKS_H
#define ZMINI_BLOCKS_H
#include <stdint.h>
#include <blocks.h>

static int zmini_count_one(unsigned char *block, unsigned long size, void *ctx)
{
    (void)block;
    (void)size;
    *(uint64_t *)ctx += 1;
    return 0;
}

static inline int zmini_count_blocks(uint64_t *count)
{
    *count = 0;
    return each_block(zmini_count_one, count);
}
#endif
```

`zmini.hero`
```
## zmini: zlib compression, and the blocks libblocks holds

extern "zmini_z.h" link "z"
    constant Z_OK: i64
    constant Z_BUF_ERROR: i64
    constant Z_MEM_ERROR: i64
    constant Z_DATA_ERROR: i64
    constant Z_STREAM_ERROR: i64
    constant ZMINI_TOO_LARGE: i64
    function compressBound(source_len: u32) -> u64
    function zmini_compress2(@dest: [u8] counted_by dest_len lent,
        @dest_len: u64,
        source: [u8] counted_by source_len lent,
        source_len: u64,
        level: i32) -> i64
    function zmini_uncompress(@dest: [u8] counted_by dest_len lent,
        @dest_len: u64,
        source: [u8] counted_by source_len lent,
        source_len: u64) -> i64

extern "zmini_blocks.h" link "blocks"
    function zmini_count_blocks(@count: u64) -> i64

# Compresses bytes with zlib.
#
# - `data`: the bytes to compress, at most 4,294,967,295 of them.
# - `level`: zlib's level, 0 to 9, or -1 for zlib's default.
function compress_bytes(data: [u8] lent, level: i32) -> [u8]?
    size = match to_u32(data.len())
        .ok s => s
        .err _ => return fail(code: "too_large", msg: "zmini compresses at most 4,294,967,295 bytes")
    out: [u8] @= []
    out_len @= compressBound(size)
    code = zmini_compress2(dest: @out, dest_len: @out_len, source: data,
        source_len: to_u64(size)?, level: level)
    if code != Z_OK
        return fail(code: zlib_code(code), msg: f"compress2 answered {code}")
    used = to_i64(out_len)?
    return ok(out.slice(from: 0, to: used))

# Uncompresses bytes that zlib compressed.
#
# - `data`: the compressed bytes.
# - `size`: the length of the original bytes, or more.
function uncompress_bytes(data: [u8] lent, size: u64) -> [u8]?
    out: [u8] @= []
    out_len @= size
    code = zmini_uncompress(dest: @out, dest_len: @out_len, source: data,
        source_len: to_u64(data.len())?)
    if code != Z_OK
        return fail(code: zlib_code(code), msg: f"uncompress answered {code}")
    used = to_i64(out_len)?
    return ok(out.slice(from: 0, to: used))

# Answers how many blocks the blocks library holds.
function block_count() -> u64?
    n: u64 @= 0
    rc = zmini_count_blocks(@n)
    if rc != 0
        return fail(code: "each_block_failed", msg: f"each_block answered {rc}")
    return ok(n)

# Names a zlib result code as a stable error code.
#
# - `code`: what zlib answered.
function zlib_code(code: i64) -> str
    if code == Z_BUF_ERROR
        return "buffer_too_small"
    if code == Z_MEM_ERROR
        return "out_of_memory"
    if code == Z_DATA_ERROR
        return "corrupt_data"
    if code == Z_STREAM_ERROR
        return "bad_level"
    if code == ZMINI_TOO_LARGE
        return "too_large"
    return "zlib_error"

# Compressing then uncompressing gives back the same bytes.
test "compress_bytes: round trip"
    data: [u8] = [104, 101, 108, 108, 111, 104, 101, 108, 108, 111]
    packed = compress_bytes(data: data, level: 9).must()
    back = uncompress_bytes(data: packed, size: 10).must()
    assert back == data
```

**2. Commands before publishing 1.0.0, in order**

1. **`heroes check zmini.hero`**: type-checks the Heroes code only. The specification names this command only in a sentence that excludes the C checks: "At `heroes build`, `run` and `test`, never at `heroes check`, clang checks every result type, constant and record field against that header". No sentence says what it checks, or that it runs on a module without `main`.
2. **`heroes doc zmini.hero`**: checks that every doc comment names each parameter once, in order. Quote: "`heroes doc` … refuses a comment whose lines do not name each parameter once, in order."
3. **`heroes test zmini.hero`**: runs the round-trip test, and clang checks the extern groups against `zmini_z.h` and `zmini_blocks.h`. Quotes: "`test` blocks run only when asked for" and "At `heroes build`, `run` and `test` … clang checks every result type, constant and record field against that header". No sentence says that `heroes test` runs on a module without `main`.
4. **Step 3 again on macOS, Linux and Windows.** This is the only way to catch a width that is right on one platform and wrong on another. My basis is "To build on every platform, C's `long` is `i32` as a parameter…". No sentence names a cross-platform or cross-target command.
5. **A consumer build against a local copy**: in a scratch directory, a `heroes.toml` with `[dependencies.zmini] path = "../zmini"`, then `heroes run count.hero`. This checks that `use <zmini>/zmini` resolves and that the package's own headers are found from a consumer. Quote: "…or by a local `path` alone, which nothing verifies." No sentence says how a package's own header is found.
6. **Publishing itself**: no sentence names a publish command, how the `sum` is computed, or where the version 1.0.0 is written. I would run nothing here that I could quote.

**3. `count.hero` and the commands to run it**

```
use <zmini>/zmini

function main()
    match zmini.block_count()
        .ok n => print(n)
        .err e
            print(f"count: {e.code}: {e.msg}")
            exit(code: 1)
```

1. **`heroes add zmini`**: writes `[dependencies.zmini]` with version and `sum` into `heroes.toml` beside `count.hero`. Quote: "`heroes add json` writes that entry". No sentence says how to pick 1.0.0 as the version.
2. **zlib, libblocks and their headers must be on the machine.** No command does this; no sentence says it.
3. **`heroes run count.hero`**: builds, which includes the clang checks and linking `z` and `blocks`, then runs and prints the number. Quote: "`heroes run f.hero` builds and runs it." The other route is `heroes build count.hero` and then running the binary. Its name is unspecified: "`heroes build f.hero` writes its binary".

**4. Why each type**

- **`compressBound(source_len: u32) -> u64`**: the parameter is `unsigned long`, so `u32`; the result is `unsigned long`, so `u64` (the §13 sentence quoted above). As a result, the 4 GiB input limit is in the API on every platform, and `compress_bytes` checks it with `to_u32`.
- **`zmini_compress2`** (all from my own header):
  - `@dest: [u8] counted_by dest_len lent`: "Where C writes several, `@md: [u8] counted_by N lent`…".
  - `@dest_len: u64` for `uint64_t *`: "`@n: u64` where it says `size_t *`".
  - `source: [u8] counted_by source_len lent` for `const unsigned char *`: my inference. The specification never says what an array that isn't `@` maps to.
  - `source_len: u64` for `uint64_t`: own width and sign.
  - `level: i32` for `int`: "`i32` where C says int".
  - Result `i64`: "a result … may be any integer type that holds every value". I chose it so that comparing with the `i64` constants needs no conversion.
- **`zmini_uncompress`**: the same reasons.
- **Constants `Z_*: i64`**: "a constant may be any integer type that holds every value of C's type".
- **`zmini_count_blocks(@count: u64) -> i64`**: an out-parameter for `uint64_t *`, and the `int` result widened as above.
- **`each_block` is not bound directly.** Its callback's `unsigned long` "has no one width", and its `unsigned char *` would have to be a `cstr` (wrong: it isn't zero-terminated) or a handle `tag uint8_t`.

## verdict

**object**

## choice_points

1. **Direct binding vs. own header.** I used my own headers, because the specification requires them for `uLongf *` and for the callback's `unsigned long`. If I had bound `@dest_len: u64` against `uLongf *`, it would match on Linux and macOS, and only the Windows build would refuse it. If none was run there, the mistake would go unnoticed.
2. **`compressBound` parameter.** I used `u32`; `u64` matches exactly on LP64 and goes unnoticed until a Windows build. I bound it directly rather than through the shim, which leaves a 4 GiB cap everywhere.
3. **Where my headers live and how they are compiled** (package root, `static inline`, included by the generated C). The specification doesn't say. If I'm wrong, clang refuses at build ("file not found" or an undefined symbol), so it would not go unnoticed.
4. **Counting in C vs. a Heroes callback.** Heroes can't hold state across callback calls, so the only other route is a C helper anyway. A Heroes callback with `unsigned long` would be refused, or would pass only on LP64; the specification doesn't say which.
5. **Input array without `@`** (`source: [u8] counted_by … lent`) as a const pointer. This is inferred, not stated. The other choice, `@source`, needs a cell and would let C write. A wrong reading may be refused, or a copy may go unnoticed.
6. **Does `counted_by` read an in/out `@` sibling before or after the call?** I slice to `dest_len` afterwards, which is safe under either reading. Without the slice, under the "before" reading, the output would carry trailing zeros unnoticed.
7. **Result type `i64` vs. `i32`.** If I'd chosen `i32`, comparing it with the `i64` constants would be refused at compile time, so this one is caught.
8. **How errors are mapped** (the `too_large` sentinel −100, code names). This is my design and is invisible to the tools.
9. **Publishing manifest, version field, publish command and `sum`.** The specification has none. I invented none and said so. A model that invents one goes unnoticed until the tools reject it.
10. **Version selection in `heroes add`.** Unspecified; the default could quietly pick another version.
11. **Whether `heroes check` and `heroes test` work on a module without `main`.** Unspecified; a wrong guess would be refused visibly.
12. **Named arguments where they are optional** (in the test). Harmless either way.

## argument

The specification decides the hard part well. Its `unsigned long` rule (`u32` as a parameter, `u64` as a result, no one width for out-parameters and callbacks) forced a shim, and the out-parameter and `counted_by` forms followed. But it then leaves me to guess the very things that sentence makes necessary: where "a header of your own" lives in a package, how it is found from a consumer, and whether its inline functions are compiled. It also never says how a const input array is declared, or when `counted_by` reads an in/out length. Item 2 is mostly unanswerable from the text: there is no publish command, no manifest, no version field and no `sum` procedure. Worse, the width errors it warns about are refused only on the platform where they differ, so a Linux-only check passes them.

## prediction

Of 10 models given these files:

- At least 7 use `u32` for `compressBound`'s parameter and `u64` for its result.
- At most 5 write a shim header for the `uLongf *` out-parameters and do the block counting in C.
- At least 6 invent a publish command or a manifest field without flagging it as absent from the specification.
- Fewer than 3 match my file set and command list.

## condition

- **Toward approve:** if most models (≥7/10) produced a working shim, found the header correctly from a consumer, and flagged publishing as unspecified rather than inventing it, the gaps don't mislead in practice.
- **Toward veto:** if most models bound `uLongf *` as `@…: u64` directly and the Linux build accepted it, the specification would be misleading in effect, not merely incomplete.

## context

Only `brief.md`, `spec.md` and `task.md` from this directory reached me, plus the agent's system prompt: Claude Agent SDK, the working directory and the date. No other instruction file, project rules, memory or document was read or supplied. The directory path mentions "heroes-lang", but I opened nothing outside these three files.