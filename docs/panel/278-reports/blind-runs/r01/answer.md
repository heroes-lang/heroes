## answer

**1. `zmini.hero`, whole**

```
## zmini: zlib's one-shot compression and the blocks library, for Heroes programs.

## Bindings to C

# Byte copies between memory C holds and an array of this module, used to keep a count.
extern "string.h"
    function memcpy(@dst: [u8] counted_by n lent, src: ptr, n: u64) -> ptr
    function memmove(dst: ptr, @src: [u8] counted_by n lent, n: u64) -> ptr

# zlib, declared at the width `unsigned long` has on macOS and Linux.
extern "zlib.h" link "z"
    constant Z_OK: i64
    constant Z_BUF_ERROR: i64
    constant Z_MEM_ERROR: i64
    constant Z_DATA_ERROR: i64
    constant Z_STREAM_ERROR: i64
    constant Z_DEFAULT_COMPRESSION: i32
    function compressBound(sourceLen: u64) -> u64
    function compress2(@dest: [u8] counted_by destLen lent, @destLen: u64 lent,
        @source: [u8] counted_by sourceLen lent, sourceLen: u64, level: i32) -> i64
    function uncompress(@dest: [u8] counted_by destLen lent, @destLen: u64 lent,
        @source: [u8] counted_by sourceLen lent, sourceLen: u64) -> i64

# The blocks library, which calls `f` once per block until `f` answers other than 0.
extern "blocks.h" link "blocks"
    function each_block(f: (function(block: ptr, size: u64, ctx: ptr) -> i32),
        @ctx: [u8] counted_by 8 lent) -> i64

## Compression

# Compresses `data` with zlib at `level`, answering the compressed bytes.
#
# - `data`: the bytes to compress.
# - `level`: 0 to 9, or `Z_DEFAULT_COMPRESSION`.
function compress_bytes(data: [u8], level: i32) -> [u8]?
    n = to_u64(data.len())?
    out: [u8] @= []
    out_len @= compressBound(n)
    src @= data
    rc = compress2(dest: @out, destLen: @out_len, source: @src, sourceLen: n, level: level)
    if rc != Z_OK
        return fail(code: zlib_code(rc), msg: f"compress2 answered {rc}")
    return ok(out.slice(from: 0, to: to_i64(out_len)?))

# Compressed bytes come back whole.
test "compress_bytes: round trip"
    text: [u8] = [104, 101, 108, 108, 111]
    packed = compress_bytes(text, Z_DEFAULT_COMPRESSION).must()
    assert uncompress_bytes(packed, 5).must() == text

# Uncompresses `data` into at most `size` bytes, answering them.
#
# - `data`: bytes `compress_bytes` answered.
# - `size`: the most bytes the result may hold.
function uncompress_bytes(data: [u8], size: i64) -> [u8]?
    cap = to_u64(size)?
    n = to_u64(data.len())?
    out: [u8] @= []
    out_len @= cap
    src @= data
    rc = uncompress(dest: @out, destLen: @out_len, source: @src, sourceLen: n)
    if rc != Z_OK
        return fail(code: zlib_code(rc), msg: f"uncompress answered {rc}")
    return ok(out.slice(from: 0, to: to_i64(out_len)?))

# The error code this module gives for a zlib result other than `Z_OK`.
#
# - `rc`: what zlib answered.
function zlib_code(rc: i64) -> str
    if rc == Z_BUF_ERROR
        return "buffer_too_small"
    if rc == Z_MEM_ERROR
        return "out_of_memory"
    if rc == Z_DATA_ERROR
        return "corrupt_data"
    if rc == Z_STREAM_ERROR
        return "bad_level"
    return "zlib_failed"

## Blocks

# How many blocks the blocks library holds.
function block_count() -> i64
    counter: [u8] @= [0, 0, 0, 0, 0, 0, 0, 0]
    _ = each_block(f: count_block, ctx: @counter)
    return from_le(counter)

# The count is never negative.
test "block_count: counts"
    assert block_count() >= 0

# Adds one to the count `ctx` reaches, and asks for the next block.
#
# - `block`: the block's bytes, unread.
# - `size`: the block's length, unread.
# - `ctx`: the eight bytes `block_count` lent to C.
function count_block(block: ptr, size: u64, ctx: ptr) -> i32
    _ = block
    _ = size
    count: [u8] @= []
    _ = memcpy(dst: @count, src: ctx, n: 8)
    count @ plus_one(count)
    _ = memmove(dst: ctx, src: @count, n: 8)
    return 0

# Adds one to a count held as eight bytes, least significant first.
#
# - `bytes`: the count.
function plus_one(bytes: [u8]) -> [u8]
    out @= bytes
    i @= 0
    while i < 8
        if out[i] < 255
            out[i] @ out[i] + 1
            return out
        out[i] @ 0
        i @ i + 1
    return out

# A carry moves into the next byte.
test "plus_one: carries"
    start: [u8] = [255, 0, 0, 0, 0, 0, 0, 0]
    assert from_le(plus_one(start)) == 256

# The count held as eight bytes, least significant first.
#
# - `bytes`: the count.
function from_le(bytes: [u8]) -> i64
    n @= 0
    i @= 7
    while i >= 0
        n @ n * 256 + to_i64(bytes[i]).must()
        i @ i - 1
    return n
```

**No other files.** The spec describes no package manifest: nothing for a name, a version or C library dependencies. It also says "a program that uses no package has no catalogue", so `zmini` has no `heroes.toml`. That was my decision; the spec doesn't say it.

**This is not portable.** `unsigned long` is 64 bits on macOS and Linux but 32 bits on Windows. The spec says "a parameter and a field are declared at the header's own width and sign… one that disagrees is refused", and an out-parameter's target is "held to the same width and sign". There is no way to declare a type per platform. So I don't think any declaration of `uLongf *destLen` can build on all three systems. The one above is correct on macOS and Linux and should be refused when built on Windows.

**2. Commands before publishing 1.0.0, in order**

1. **`heroes doc zmini.hero`** checks that every doc comment names each parameter once, in order, and lists the examples.
   - It rests on: "`heroes doc` prints a module's declarations, what documents them and their examples, and refuses a comment whose lines do not name each parameter once, in order."
   - No sentence gives its argument form.
2. **`heroes test zmini.hero`, run on macOS, on Linux and on Windows** compiles the module, which includes the check of the externs against their headers, then runs the tests. The Windows run is where I'd expect the `unsigned long` refusal to show up.
   - It rests on: "`test` blocks run only when asked for; ordinary builds ignore them"; "clang checks every result type, constant and record field against that header"; "one that disagrees is refused"; and "a run where every test skipped fails".
   - No sentence says to test on each platform or how, and none names `heroes test`'s arguments.
3. **A scratch program that uses the package through a local `path` entry, then built** checks the package the way a program will see it.
   - It rests on: "or by a local `path` alone, which nothing verifies".
   - No sentence names a build command or says how to write a `path` entry.
4. **Setting the version, computing the `sum` and publishing:** no sentence says any of these. No command is named.

**3. `count.hero`**

```
use <zmini>/zmini

function main()
    print(zmini.block_count())
```

Commands, in order:

1. **`heroes add zmini`** writes the `[dependencies.zmini]` entry (version 1.0.0 and `sum`) into `heroes.toml` beside `count.hero`.
   - It rests on: "`heroes add json` writes that entry" and "the program's catalogue `heroes.toml`, beside the file you compile, names with its source, exact version and `sum`".
2. **Install zlib and libblocks on the system** so `link "z"` and `link "blocks"` resolve. No sentence says this.
3. **Compile `count.hero`.** It rests on: "the file you compile holds `function main()`". No sentence names the command; I'd guess `heroes build count.hero`.
4. **Run the binary it produces.** No sentence says how; I'd guess `./count`. It prints the number, as in "`print` writes its values with no separator and exactly one trailing newline".

**4. Why each type in each `extern`**

- **`memcpy` and `memmove` (from `string.h`):**
  - `@dst` / `@src: [u8] counted_by n lent`: these are the Heroes side of the copy. The spec allows "bytes where the header says `void *`", with `n` as the sibling count.
  - The other side is `ptr`, because "what a ptr points at" is exempt from the width check.
  - `n: u64` follows the spec's own example: "`u64` where it says `size_t`" (64 bits on all three systems).
  - The result is `ptr`.
  - The `string.h` group exists only because I found no other way for a callback to keep state (see the choice points).
- **`compressBound`:**
  - `sourceLen: u64` is `unsigned long` at its LP64 width.
  - The result is `u64`: "a result may be wider than C's", so it is safe on Windows too.
- **`compress2` and `uncompress`:**
  - `@dest: [u8] counted_by destLen lent`: C writes several bytes, so the out-buffer form is used, with `destLen` telling C how many.
  - `@destLen: u64 lent`: an out-parameter whose one element must match `uLongf` (64-bit on LP64). This is the declaration I expect Windows to refuse.
  - `@source: [u8] counted_by sourceLen lent`: the spec gives no form for a const input array, so I used the specified `@` form. C doesn't write it.
  - `sourceLen: u64`: same reason as `compressBound`.
  - `level: i32`: "`i32` where C says int".
  - The result is `i64`: a wider result is allowed, and it compares with the group's `i64` constants without a conversion.
- **Constants:** the `Z_…` error codes are `i64` to compare with the results. `Z_DEFAULT_COMPRESSION` is `i32` so it can be passed as `level`.
- **`each_block`:**
  - `f` is a callback with no marks (the spec says callback parameters take "neither mark"):
    - `block: ptr` because `unsigned char *` isn't NUL-terminated, so it isn't a `cstr`.
    - `size: u64` is `unsigned long` at LP64 width.
    - `ctx: ptr`, so it can be passed to `memcpy`.
    - Its result is `i32`, exactly `int`, because a callback's result goes to C.
    - The two `ptr` parameters share a type, so the type names them.
  - `@ctx: [u8] counted_by 8 lent`: eight bytes, which C hands back to `f` as `void *`.
  - The result is `i64`. Its meaning isn't given, so it is discarded.

## verdict
object

## choice_points
- **Width of `unsigned long` / `uLongf *`.** I chose `u64` (LP64).
  - Choosing `u32` would fail on macOS and Linux instead.
  - A by-value `u32` would build everywhere (C widens it exactly) but caps input at 4 GiB. The out-parameter has no portable form either way.
  - The other route is a hand-built 8-byte little-endian buffer lent as `ptr counted_by 8`. That relies on fixed-array fields in a plain record, which the spec doesn't describe.
  - The tools should refuse a mismatch, but only on the platform being built. The publisher on macOS sees nothing, and a Windows user gets the refusal.
- **Callback `size` width.** I chose `u64`. It is unclear whether "C converts exactly" applies in the C-to-Heroes direction. `u32` might be refused on LP64 or quietly truncate; I can't tell.
- **How the callback counts.** The spec has no closures, no globals, and no mailbox allowed as a callback parameter. I chose an 8-byte buffer passed as `ctx` and read and written through libc `memcpy`/`memmove`. This adds a third `extern` group, which the task's "two groups" doesn't mention.
  - The likely first try, a global or captured counter, is refused by the compiler.
  - Using `each_block`'s return value is unspecified and would be wrong without anyone noticing.
- **`const Bytef *source`.** I chose `@[u8] counted_by … lent`. Without `@`, the grammar accepts it but the semantics are unspecified; I don't know whether that would be refused or accepted.
- **Length of `dest` after the call.** "leaves the array exactly those N" doesn't say whether N is read before or after the call. I slice explicitly. Without the slice, the result might keep trailing zeros without anyone noticing.
- **Unused callback parameters.** The type has to name the `ptr` pair, so I wrote `_ = block` and `_ = size` rather than `_` names. Getting this wrong would be refused as an unused parameter or a type mismatch.
- **Result widths.** `i64` versus `i32` for `int` results. Both are accepted.
- **`each_block`'s result.** Discarded. Its meaning isn't given; misreading it would go unnoticed.
- **`len()`'s type.** I assumed `i64`. If it's wrong, the compiler refuses it.
- **Package files, publishing, build and run commands.** None are specified. I wrote no manifest and guessed the commands. Nothing checks any of this.
- **Names.** `compress_bytes` and `uncompress_bytes`, to avoid C's `compress`. A clash is unspecified.

## argument
The spec fixes C widths per header ("`u64` where it says `size_t`"), but it has no way to declare types per platform. So `unsigned long`, 64-bit on macOS and Linux and 32-bit on Windows, can't be bound portably. That is the central issue of this task, and the spec says nothing about it. Wrong choices are refused, but only on the platform where the mismatch exists, so they reach a published 1.0.0. The spec also gives a callback no way to keep state: no closures or globals, and no mailbox as a callback parameter. Counting blocks needed a libc trick that I invented. The spec names no build, run or publish commands and no package manifest. The model is left to guess on several separate points, without being actively misled.

## prediction
At least 70% of models given these files will declare `uLong`/`uLongf` as `u64` without noting that Windows can't be served. At most 20% will flag that no portable declaration exists. At most 15% will produce a block counter that compiles: most will try a mutable cell captured by the callback or a global. At most 25% will list a publish command without saying the spec names none. Fewer than 10% will match my full answer.

## condition
I would approve if experiments showed that most models produce a declaration the toolchain accepts on all three platforms, which would mean the spec does express this and I missed it, and a working block counter, with no guessed commands. I would veto if the build on Windows accepted `@destLen: u64` against `uLongf *`, so the mismatch passes unnoticed.

## context
Only `brief.md`, `spec.md` and `task.md` from this directory, plus the system framing that I am a Claude agent working in this directory. No other instruction, memory, rule or document reached my context.