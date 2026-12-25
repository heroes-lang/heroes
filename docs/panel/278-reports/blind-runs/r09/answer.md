# Report: zmini (two C bindings) against the Heroes specification

## answer

### 1. The package files

The package root holds three files: `zmini.hero`, `zmini_zlib.h` and `zmini_blocks.h`. I wrote no package manifest and no version file. The specification describes neither, and I chose not to invent one.

There are two header files because the spec requires them. It says: "a field, an out-parameter, an array, or a callback's parameter or result of either has no one width, and a header of your own converts it." That rule covers `uLongf *` in zlib and `unsigned long size` in the callback.

**`zmini_zlib.h`**
```c
#ifndef ZMINI_ZLIB_H
#define ZMINI_ZLIB_H
#include <stdint.h>
#include <limits.h>
#include <zlib.h>

/* Answered when a length does not fit this platform's unsigned long. */
#define ZMINI_TOO_LARGE (-100)

static inline int zmini_compress2(Bytef *dest, uint64_t *dest_len,
                                  const Bytef *source, uint64_t source_len, int level)
{
    if (*dest_len > (uint64_t)ULONG_MAX || source_len > (uint64_t)ULONG_MAX)
        return ZMINI_TOO_LARGE;
    uLongf n = (uLongf)*dest_len;
    int rc = compress2(dest, &n, source, (uLong)source_len, level);
    *dest_len = (uint64_t)n;
    return rc;
}

static inline int zmini_uncompress(Bytef *dest, uint64_t *dest_len,
                                   const Bytef *source, uint64_t source_len)
{
    if (*dest_len > (uint64_t)ULONG_MAX || source_len > (uint64_t)ULONG_MAX)
        return ZMINI_TOO_LARGE;
    uLongf n = (uLongf)*dest_len;
    int rc = uncompress(dest, &n, source, (uLong)source_len);
    *dest_len = (uint64_t)n;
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

**`zmini.hero`**
```
## zmini: zlib's one-shot compression, and how many blocks the blocks library holds.

# zlib, through this package's header, which carries `uLongf *` as `uint64_t *`.
extern "zmini_zlib.h" link "z"
    constant Z_OK: i32
    constant Z_BUF_ERROR: i32
    constant Z_MEM_ERROR: i32
    constant Z_DATA_ERROR: i32
    constant Z_DEFAULT_COMPRESSION: i32
    constant ZMINI_TOO_LARGE: i32
    function compressBound(source_len: u32) -> u64
    function zmini_compress2(@dest: [u8] counted_by dest_len lent, @dest_len: u64,
        source: [u8] counted_by source_len lent, source_len: u64, level: i32) -> i32
    function zmini_uncompress(@dest: [u8] counted_by dest_len lent, @dest_len: u64,
        source: [u8] counted_by source_len lent, source_len: u64) -> i32

# The blocks library, through this package's header, which counts the blocks in C.
extern "zmini_blocks.h" link "blocks"
    function zmini_count_blocks(@count: u64) -> i32

# The stable error code for a zlib result that is not `Z_OK`.
#
# - `rc`: what zlib answered.
function zlib_code(rc: i32) -> str
    if rc == Z_BUF_ERROR
        return "buffer_too_small"
    else if rc == Z_MEM_ERROR
        return "out_of_memory"
    else if rc == Z_DATA_ERROR
        return "corrupt_data"
    else if rc == ZMINI_TOO_LARGE
        return "too_large"
    return "zlib_error"

# Compresses `data` with zlib at `level`.
#
# - `data`: the bytes to compress, at most 4 GiB.
# - `level`: 0 to 9, or `Z_DEFAULT_COMPRESSION`.
function compress(data: [u8], level: i32) -> [u8]?
    source_len = match to_u32(data.len())
        .ok n => n
        .err _ => return fail(code: "too_large", msg: "zlib's length is 32 bits on Windows")
    dest: [u8] @= []
    dest_len @= compressBound(source_len)
    rc = zmini_compress2(dest: @dest, dest_len: @dest_len,
        source: data, source_len: to_u64(source_len)?, level: level)
    if rc != Z_OK
        return fail(code: zlib_code(rc), msg: f"compress2 answered {rc}")
    return ok(dest.slice(from: 0, to: to_i64(dest_len)?))

# Decompresses `data`, which holds at most `size` bytes once decompressed.
#
# - `data`: bytes `compress` produced.
# - `size`: the most bytes the result may hold.
function decompress(data: [u8], size: i64) -> [u8]?
    dest: [u8] @= []
    dest_len @= to_u64(size)?
    rc = zmini_uncompress(dest: @dest, dest_len: @dest_len,
        source: data, source_len: to_u64(data.len())?)
    if rc != Z_OK
        return fail(code: zlib_code(rc), msg: f"uncompress answered {rc}")
    return ok(dest.slice(from: 0, to: to_i64(dest_len)?))

# Answers how many blocks the blocks library holds.
function block_count() -> u64?
    count: u64 @= 0
    rc = zmini_count_blocks(@count)
    if rc != 0
        return fail(code: "blocks_failed", msg: f"each_block answered {rc}")
    return ok(count)

# Compressing then decompressing gives the bytes back.
test "compress: a round trip gives the bytes back"
    text: [u8] = ['h', 'e', 'l', 'l', 'o', 'h', 'e', 'l', 'l', 'o']
    packed = compress(text, level: Z_DEFAULT_COMPRESSION).must()
    assert decompress(packed, size: 10).must() == text

test "decompress: too small a size fails buffer_too_small"
    text: [u8] = ['a', 'b', 'c', 'd']
    packed = compress(text, level: 9).must()
    match decompress(packed, size: 2)
        .ok _ => assert false
        .err e => assert e.code == "buffer_too_small"
```

### 2. Commands before publishing 1.0.0, in order

1. **`heroes check zmini.hero`**: checks syntax, types, unused bindings and the other compile errors, without clang's header check. I rest it on: "At `heroes build`, `run` and `test`, never at `heroes check`, clang checks every result type…". That sentence only shows the command exists. **No sentence** says what it checks, or whether it accepts a module that has no `main`.
2. **`heroes doc zmini.hero`**: refuses doc comments that misname parameters. I rest it on: "`heroes doc` prints a module's declarations, what documents them and their examples, and refuses a comment whose lines do not name each parameter once, in order."
3. **`heroes test zmini.hero`, run once each on macOS, Linux and Windows**: runs the tests, has clang check the declarations against the headers, and links `z` and `blocks`. I rest it on: "`test` blocks run only when asked for" and "At `heroes build`, `run` and `test` … clang checks every result type, constant and record field against that header". **No sentence** says I must do this on each platform, or that `heroes test` accepts a file without `main`. Running it three times is my own reading of "To build on every platform".
4. **A trial consumer, run on each platform.** I put `count.hero` (item 3) in a directory next to the package, with a `heroes.toml` I write by hand: `[dependencies.zmini]` and `path = "../zmini"`. Then I run **`heroes run count.hero`**. This checks the package as a program uses it, including `use <zmini>/zmini` and the blocks link. I rest it on: "…or by a local `path` alone, which nothing verifies", and "`heroes run f.hero` builds and runs it."
5. **The publish step itself.** **No sentence** names a publish command, where version 1.0.0 is written, how a `sum` is computed, or what an index is. I would stop here and ask.

### 3. The program `count.hero`
```
use <zmini>/zmini

constant FAILED: i64
    1

function main()
    match zmini.block_count()
        .ok n => print(n)
        .err e =>
            print(f"block_count failed: {e.code}: {e.msg}")
            exit(code: FAILED)
```

Commands, in order:
1. **`heroes add zmini`**: writes the `[dependencies.zmini]` entry (version and `sum`) into `heroes.toml`, beside `count.hero`. I rest it on: "`heroes add json` writes that entry". **No sentence** says which version it picks.
2. **`heroes check count.hero`** (optional): type-checks the program. The same sentence as before shows only that the command exists.
3. **`heroes run count.hero`**: builds the program, which brings clang's header checks and the links to `z` and `blocks`, then runs it and prints the count. I rest it on: "`heroes run f.hero` builds and runs it." **No sentence** says how `zlib.h`, `blocks.h`, the libraries, or the package's own headers are found.

### 4. Why each type in each `extern` declaration

- **`compressBound(source_len: u32) -> u64`**: C's parameter and result are both `unsigned long`. The spec decides: "`unsigned long` is `u32` and `u64`" (parameter, then result). I bound it directly because it has no out-parameter. The cost is a 4 GiB cap on input, which `compress` reports as `too_large`.
- **`zmini_compress2` and `zmini_uncompress`:**
  - **`@dest: [u8] counted_by dest_len lent`**: C writes several `Bytef` (`unsigned char`). The spec's form is "`@md: [u8] counted_by N lent`", and `u8` matches unsigned char's width and sign. Starting from an empty array works because C gets "the array's own then zeros".
  - **`@dest_len: u64`**: an out-parameter of `uLongf` "has no one width", so my header turns it into `uint64_t *`. Then "What it points at is ONE element, held to the same width and sign" gives `u64`.
  - **`source: [u8] counted_by source_len lent`**: the source is const and only read. `lent` is there because "a parameter … is taken to keep what it is handed unless declared `lent`".
  - **`source_len: u64`**: my header declares it `uint64_t`, so it is 64 bits on every platform. The header checks it against `ULONG_MAX`.
  - **`level: i32`**: C's `int` ("`i32` where C says int").
  - **Result `i32`**: C's `int`. This also lets it compare with the constants without a conversion.
- **Constants as `i32`**: they are int macros, and "a constant may be any integer type that holds every value of C's type". I picked `i32` rather than `i64` so that `rc != Z_OK` type-checks, since there are no implicit conversions.
- **`zmini_count_blocks(@count: u64) -> i32`**: the out-parameter is `uint64_t *`, so `u64`, and the result is C's `int`. I did not bind `each_block` directly:
  - its callback's `unsigned long size` has no one width;
  - its `unsigned char *` would have to be a handle;
  - a callback can only be a top-level function, and the language has no mutable globals, so a callback written in Heroes has nowhere to keep a count except C memory behind `ctx`.

  So the counting callback is written in C, in my header.

## verdict

**object**

## choice_points

1. **Shim headers for `uLongf *` and the callback's `unsigned long`.** The text decided this. If I had used `@dest_len: u64` directly, I expect clang to refuse it on Windows (32-bit `long`); that is refused, but only on that platform. If I had used `u32`, it would be refused on Linux and macOS.
2. **Shims written as `static inline` in headers, not in a `.c` file.** The spec gives no way for a package to compile C, so this was my choice. If it is wrong, the link fails, so the tools refuse it.
3. **Where the package's own headers are found (package root).** The spec is silent, so this is my choice. If wrong, the build is refused.
4. **Counting in C rather than through a Heroes callback with `ctx`.** My choice. The other route needs `c.n.ptr()` lent to a `ptr counted_by 8 lent` plus a C helper to increment. Whether that cell counts as "re-bound" is unclear, and the compiler might refuse it.
5. **`counted_by` naming an `@` sibling (`dest_len`), and on a non-`@` source array.** The spec shows only the `@` form, so this is my choice. If not allowed, it is refused. The text is also unclear whether N is read before or after the call. My `slice` gives the right result either way, so that difference would go unnoticed.
6. **`compressBound` bound directly as `u32`, capping input at 4 GiB.** My choice. Putting it in the shim with `uint64_t` would lift the cap. Either one compiles; the cap would go unnoticed except at run time, where it is reported as `too_large`.
7. **Treating a non-zero result from `each_block` as failure.** The task does not say what it returns, so this is my choice. If wrong, it goes unnoticed.
8. **`link "z"` rather than `pkgconfig "zlib"`.** My choice, following the task's wording. On Windows the library may be named differently; that would be refused at link.
9. **No manifest, no version file, no publish command.** The spec is silent. Whatever I invented would be unchecked.
10. **`heroes check` and `heroes test` on a module without `main`.** The spec is silent. If the tools refuse it, that is noticed.
11. **Exit code as a named constant.** The text decided: a code "written as a number is refused". Writing `exit(code: 1)` would be refused.
12. **The raw externs are visible to users as `zmini.zmini_compress2` and so on.** My choice. Moving them under `internal/` would contradict the task's "one module". Leaving them visible goes unnoticed.

## argument

The specification decides the hard part correctly, and on the page: `unsigned long` is `u32` as a parameter and `u64` as a result, and an out-parameter or callback parameter of `long` needs "a header of your own". A careful reader is led to shim headers.

Everything around that is left to guess. Nothing says:
- how a package compiles or locates its own C header;
- whether `check` or `test` accept a module without `main`;
- what `heroes check` checks;
- how to publish, or where a version lives;
- how a callback can keep any state.

Item 2's last step therefore has no textual basis at all. A model gets the types right but invents the packaging and publishing steps.

## prediction

Of models given these files:
- at least 60% bind `compressBound` as `u32 -> u64`;
- at most 50% write a shim header for `uLongf *`;
- at most 35% avoid binding `each_block`'s callback with a fixed-width `size`;
- at least 50% name a publish command or manifest that the specification does not contain.

## condition

I would move to **approve** if the tools accept a header-only shim found at the package root, `heroes test` accepts a module without `main`, and the specification gains sentences on publishing, so that most models reproduce this answer without inventing anything.

I would move to **veto** if the tools accept `@dest_len: u64` directly against `uLongf *` on Windows, or the callback's `size` as `u32`, without complaint. That would mean the text's rule is not enforced, and models following it are misled.

## context

The only input files I read were `brief.md`, `spec.md` and `task.md` in this directory. The only other thing in my context was the agent system prompt: the working directory, the date, and the tool-use instructions. No other rule, contract, memory or document reached me.