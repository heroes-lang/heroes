# Report on `zmini`: does the Heroes specification lead a model to the right binding and publishing steps on its first try?

## answer

### 1. The package files

The package has three files in one directory: `zmini.hero` and two C headers of my own, `zmini_z.h` and `zmini_blocks.h`. There is no package catalogue, because `zmini` uses no package. There is also no manifest. The spec defines no file that declares a package's name or version, so the text did not decide this; I did.

**Why the headers exist.** The spec says: "a field, an out-parameter, an array, or a callback's parameter or result of either has no one width, and a header of your own converts it." Two C types fall under that sentence:
- `uLongf *` in `compress2` and `uncompress`, which is an out-parameter of `unsigned long`.
- `unsigned long size` in `each_block`'s callback.

So neither function can be bound as `zlib.h` or `blocks.h` declares it, and each group is over my own header, which includes the real one. I wrote the headers header-only with `static inline` functions. The spec mentions no C source files in a package and says "a header … converts it", so a header alone has to be enough.

**`zmini_z.h`**
```c
#ifndef ZMINI_Z_H
#define ZMINI_Z_H

#include <stdint.h>
#include <zlib.h>

/* Returned when a length does not fit this platform's unsigned long. */
#define ZMINI_TOO_LARGE (-100)

static inline int zmini_compress2(unsigned char *dest, uint64_t *dest_len,
                                  const unsigned char *src, uint64_t src_len,
                                  int level)
{
    uLongf d = (uLongf)*dest_len;
    if ((uint64_t)d != *dest_len || (uint64_t)(uLong)src_len != src_len)
        return ZMINI_TOO_LARGE;
    int rc = compress2(dest, &d, src, (uLong)src_len, level);
    *dest_len = (uint64_t)d;
    return rc;
}

static inline int zmini_uncompress(unsigned char *dest, uint64_t *dest_len,
                                   const unsigned char *src, uint64_t src_len)
{
    uLongf d = (uLongf)*dest_len;
    if ((uint64_t)d != *dest_len || (uint64_t)(uLong)src_len != src_len)
        return ZMINI_TOO_LARGE;
    int rc = uncompress(dest, &d, src, (uLong)src_len);
    *dest_len = (uint64_t)d;
    return rc;
}

#endif
```

**`zmini_blocks.h`**
```c
#ifndef ZMINI_BLOCKS_H
#define ZMINI_BLOCKS_H

#include <stdint.h>
#include <blocks.h>

static int zmini_count_one(unsigned char *block, unsigned long size, void *ctx)
{
    (void)block;
    (void)size;
    *(int64_t *)ctx += 1;
    return 0;
}

/* Counts the library's blocks into *count; answers each_block's result. */
static inline int zmini_count_blocks(int64_t *count)
{
    *count = 0;
    return each_block(zmini_count_one, count);
}

#endif
```

**`zmini.hero`**
```
extern "zmini_z.h" link "z"
    constant Z_OK: i32
    constant Z_BUF_ERROR: i32
    constant Z_MEM_ERROR: i32
    constant Z_DATA_ERROR: i32
    constant Z_STREAM_ERROR: i32
    constant ZMINI_TOO_LARGE: i32
    function compressBound(source_len: u32) -> u64
    function zmini_compress2(@dest: [u8] counted_by dest_len lent, @dest_len: u64, src: [u8] counted_by src_len lent, src_len: u64, level: i32) -> i32
    function zmini_uncompress(@dest: [u8] counted_by dest_len lent, @dest_len: u64, src: [u8] counted_by src_len lent, src_len: u64) -> i32

extern "zmini_blocks.h" link "blocks"
    function zmini_count_blocks(@count: i64) -> i32

# Turns a zlib result into nothing, or into an error naming what failed.
#
# - `rc`: the result zlib answered
# - `what`: the name of the zlib call, for the message
function zlib_result(rc: i32, what: str) -> ()?
    if rc == Z_OK
        return ok()
    if rc == Z_BUF_ERROR
        return fail(code: "buffer_too_small", msg: f"{what}: the output does not fit the size given")
    if rc == Z_MEM_ERROR
        return fail(code: "out_of_memory", msg: f"{what}: zlib ran out of memory")
    if rc == Z_DATA_ERROR
        return fail(code: "corrupt_data", msg: f"{what}: the input is not zlib data")
    if rc == Z_STREAM_ERROR
        return fail(code: "bad_level", msg: f"{what}: the level is not -1 to 9")
    if rc == ZMINI_TOO_LARGE
        return fail(code: "too_large", msg: f"{what}: a length does not fit C's unsigned long here")
    return fail(code: "zlib_error", msg: f"{what}: zlib answered {rc}")

# Compresses bytes with zlib.
#
# - `data`: the bytes to compress
# - `level`: 0 to 9, or -1 for zlib's default
function compress(data: [u8], level: i32) -> [u8]?
    src_len = to_u64(data.len())?
    out: [u8] @= []
    out_len @= compressBound(to_u32(data.len())?)
    rc = zmini_compress2(dest: @out, dest_len: @out_len, src: data, src_len: src_len, level: level)
    zlib_result(rc, "compress2")?
    return ok(out.slice(from: 0, to: to_i64(out_len)?))

# Decompresses zlib data whose original size is known.
#
# - `data`: the compressed bytes
# - `size`: the size of the original bytes
function decompress(data: [u8], size: i64) -> [u8]?
    src_len = to_u64(data.len())?
    out: [u8] @= []
    out_len @= to_u64(size)?
    rc = zmini_uncompress(dest: @out, dest_len: @out_len, src: data, src_len: src_len)
    zlib_result(rc, "uncompress")?
    return ok(out.slice(from: 0, to: to_i64(out_len)?))

# Answers how many blocks the blocks library holds.
function block_count() -> i64?
    n @= 0
    rc = zmini_count_blocks(@n)
    if rc != 0
        return fail(code: "blocks_failed", msg: f"each_block answered {rc}")
    return ok(n)

# Compressing then decompressing gives the bytes back.
test "compress: a round trip gives the bytes back"
    data: [u8] = [104, 101, 108, 108, 111, 104, 101, 108, 108, 111]
    packed = compress(data, 6).must()
    assert decompress(packed, data.len()).must() == data

# Decompressing bytes that are not zlib data fails.
test "decompress: bytes that are not zlib data fail"
    junk: [u8] = [1, 2, 3, 4]
    match decompress(junk, 10)
        .ok _ => assert false
        .err e => assert e.code == "corrupt_data"

test "block_count answers a count"
    assert block_count().must() >= 0
```

### 2. Commands before publishing 1.0.0, in order

1. **`heroes check zmini.hero`** checks the module's Heroes rules (types, unused names, named arguments and so on), but not against the C headers. The only sentence about it is "At `heroes build`, `run` and `test`, never at `heroes check`, clang checks…". That sentence tells me the command exists and what it does *not* check; no sentence says what it does check or whether a module without `main` is accepted.
2. **`heroes test zmini.hero`**, run on macOS, Linux and Windows, each with zlib and libblocks installed. It runs the tests, and clang checks the result types, constants and parameter widths against `zmini_z.h` and `zmini_blocks.h`.
   - The spec says: "`test` blocks run only when asked for", and "At `heroes build`, `run` and `test`, never at `heroes check`, clang checks every result type, constant and record field against that header".
   - Running it on all three systems comes from "To build on every platform, C's `long` is `i32` as a parameter and `i64` as a result…". The rule exists for portability, but only a build on each system shows that `link "z"` finds the library there. On Windows, zlib is often `zlib.lib`, not `z`. No sentence covers library naming per platform.
   - No sentence says `heroes test` accepts a module with no `main`.
3. **`heroes doc zmini.hero`** confirms that each doc comment names each parameter once, in order, and that the examples attach. The spec says: "`heroes doc` prints a module's declarations, what documents them and their examples, and refuses a comment whose lines do not name each parameter once, in order."
4. **Record the version 1.0.0 and publish.** No sentence says this: the spec names no publish command, no file that declares a package's name or version, and no way to ship the `.h` files with the package.

### 3. `count.hero`, and the commands from file to printed number

```
use <zmini>/zmini

function main()
    print(zmini.block_count().must())
```

1. **`heroes add zmini`** writes the `[dependencies.zmini]` entry (version and `sum`) into `heroes.toml` beside `count.hero`. The spec says: "`heroes add json` writes that entry". No sentence says how to pin 1.0.0 rather than the newest version.
2. **`heroes run count.hero`** builds the program and runs it, printing the count.
   - The spec says: "`heroes run f.hero` builds and runs it."
   - The build has clang check the package's headers ("At `heroes build`, `run` and `test` … clang checks").
   - It links `z` and `blocks` ("`link` a library when the symbols need one").
   - Before this, zlib and libblocks, with their headers, must be installed on the machine. No sentence says how that happens.

### 4. Why each type in each `extern` declaration

- **`Z_OK`, `Z_BUF_ERROR` and the other zlib codes, plus `ZMINI_TOO_LARGE`: `i32`.** They are `int` macros, and "a constant may be any integer type that holds every value of C's type". I chose `i32` so they compare with the `i32` results without a conversion.
- **`compressBound`: parameter `u32`, result `u64`.** The spec says "`unsigned long` is `u32` and `u64`", meaning `u32` as a parameter and `u64` as a result. I bound it straight, as the task asks. The cost is that inputs above 4 GiB fail `does_not_fit` at `to_u32`.
- **`zmini_compress2` and `zmini_uncompress`:**
  - `dest` is `@[u8] counted_by dest_len lent`. C writes several bytes; the spec's form for that is "`@md: [u8] counted_by N lent`". `u8` is `unsigned char` at the same width and sign. The rule that hands C "the array's own then zeros" lets an empty `[]` act as a zeroed buffer.
  - `dest_len` is `@u64`. It is an out-parameter, and "What it points at is ONE element, held to the same width and sign". My header makes that element `uint64_t`, because `uLongf *` itself has no one width.
  - `src` is `[u8] counted_by src_len lent`. It has no `@` because C only reads it. It is `lent` because "a parameter … is taken to keep what it is handed unless declared `lent`".
  - `src_len` is `u64`, matching the header's `uint64_t`. The header checks that the value fits `uLong` and returns `ZMINI_TOO_LARGE` if not.
  - `level` is `i32`, because "`i32` where C says int".
  - The result is `i32`, also for `int`.
- **`zmini_count_blocks`: `@count: i64`, result `i32`.** `count` is an `int64_t *` out-parameter; the result is `int`.
- **`each_block` itself is not bound.** Its callback's `unsigned long` must be converted in a header of my own. Heroes also has no closures and no mutable globals, so a Heroes callback could not hold a counter anyway. The counting callback is therefore C, inside my header.

## verdict

**object**

## choice_points

1. **Binding the out-parameter and the callback's `unsigned long`.**
   - My choice: a header of my own. The sentence says so, but only in the middle of a long rule; "`unsigned long` is `u32` and `u64`" just before it invites binding `@dest_len: u64` (or `u32`) directly against `uLongf *`.
   - What a wrong choice does: a direct `@u64` builds on Linux and macOS and is refused by clang on Windows. Unless someone builds on Windows, it goes unnoticed.
2. **Header with `static inline` functions, or a `.c` file.**
   - My choice: header only. The spec never mentions compiling C sources.
   - What a wrong choice does: a `.c` file would probably never be compiled, and the build would fail at link time.
3. **Where the package's headers live, and how they are found and shipped.**
   - My choice: beside `zmini.hero`. The spec says nothing.
   - What a wrong choice does: refused at build if a header is missing, but only on the user's machine, after publishing.
4. **Counting in C, or a Heroes callback through a trampoline.**
   - My choice: counting in C.
   - What the other does: a Heroes callback cannot keep state, so it would need a C counter behind `ctx: ptr` anyway. Binding `each_block` directly with `size: u64` builds on Linux and macOS and is wrong on Windows; it is refused there and unnoticed elsewhere.
5. **What length `counted_by` leaves the array after the call, the length before or after C writes the sibling.**
   - My choice: `slice` to `out_len` either way.
   - What the other does: relying on one reading would return trailing zero bytes from `compress`. That is not refused and goes unnoticed until the data is decompressed or compared.
6. **`lent` on scalar out-parameters.**
   - My choice: no `lent`, following the sqlite example.
   - What the other does: unclear. It probably changes nothing, or it is refused.
7. **`counted_by` and `lent` on the read-only `src`.**
   - My choice: used both. The spec shows `counted_by` only with `@`.
   - What a wrong choice does: likely refused if this is not allowed.
8. **`compressBound` direct with `u32`, or through the header with `u64`.**
   - My choice: direct.
   - What the other does: the header version allows inputs over 4 GiB on Linux and macOS. Either way, it is not refused.
9. **The type `len()` returns.**
   - My assumption: `i64`. The spec never says.
   - What a wrong guess does: refused at check.
10. **Whether `heroes check` and `heroes test` accept a module without `main`.** The spec is silent; a wrong guess shows up at once.
11. **How a package declares its version and is published.** The spec says nothing. A wrong guess here is not checked by any tool the spec names.
12. **Treating a non-zero `each_block` result as failure.**
   - My choice: fail. The C semantics are not given.
   - What the other does: ignoring the result would print a count even when the library reported an error. That goes unnoticed.
13. **No `layer` on either group.** zlib and libblocks do not call the platform layer, so I followed the spec's rule. Saying `layer` wrongly is probably refused ("no other group may").

## argument

The spec does decide the hardest technical point: out-parameters and callback parameters of `unsigned long` must go through a header of my own. But that sentence is buried right after a rule that reads like a complete answer ("`unsigned long` is `u32` and `u64`"). A direct binding passes on Linux and macOS, so a model building on one platform would publish a package that breaks on Windows. The spec leaves out how headers are packaged, the length `counted_by` leaves the array after the call, whether tests can run on a module with no `main`, how a version is declared, and how a package is published. Question 2 asks for the publish step, and the spec has none. The model is left to guess, not misled.

## prediction

Of models given these same files:
- At most 35% will route both `uLongf *` and the callback's `unsigned long` through a header of their own on the first try. Most will bind `@dest_len: u64` or `u32`, or a callback with `size: u64`, directly.
- At least 80% will say no sentence gives a publish command or a version declaration.
- At most 25% will name all three of `heroes check`, `test` and `doc` before publishing.

## condition

- I would move to **approve** if most models (over 70%), given these files, produced a portable binding through their own header and said the spec has no publish step.
- I would move to **veto** if most models bound `uLongf *` directly as `@u64` and called it correct by the `u32`/`u64` rule. That would show the earlier sentence actively misleads rather than leaves a guess.

## context

Only this session's system and agent instructions reached my context, plus `brief.md`, `spec.md` and `task.md`. No other instruction, rule, memory, `CLAUDE.md` or document did.