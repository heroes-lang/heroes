## answer

**1. `zmini.hero`, written whole**

```
# Binds zlib's one-shot compression and the `blocks` library, for programs on
# macOS, Linux and Windows.

## C bindings

extern "zlib.h" link "z"
    constant Z_OK: i32
    constant Z_MEM_ERROR: i32
    constant Z_BUF_ERROR: i32
    constant Z_DATA_ERROR: i32
    constant Z_STREAM_ERROR: i32
    constant Z_DEFAULT_COMPRESSION: i32
    function compressBound(source_len: u64) -> u64
    function compress2(@dest: [u8] counted_by dest_len lent, @dest_len: u64, source: [u8] counted_by source_len lent, source_len: u64, level: i32) -> i32
    function uncompress(@dest: [u8] counted_by dest_len lent, @dest_len: u64, source: [u8] counted_by source_len lent, source_len: u64) -> i32

extern "blocks.h" link "blocks"
    function each_block(f: (function(block: ptr, size: u64, ctx: ptr) -> i32), @ctx: [u8] counted_by 8 lent) -> i32

extern "string.h"
    function memcpy(@dest: [u8] counted_by n lent, src: ptr, n: u64) -> ptr
    function memmove(dest: ptr, src: [u8] counted_by n lent, n: u64) -> ptr

## Compression

# Compresses `data` with zlib at `level`.
#
# - `data`: the bytes to compress
# - `level`: 0 (none) to 9 (smallest), or `Z_DEFAULT_COMPRESSION`
function compress(data: [u8], level: i32) -> [u8]?
    source_len = to_u64(data.len()).must()
    bound = compressBound(source_len)
    out: [u8] @= zeros(bound)
    out_len @= bound
    rc = compress2(dest: @out, dest_len: @out_len, source: data, source_len: source_len, level: level)
    if rc == Z_MEM_ERROR
        return fail(code: "no_memory", msg: "zlib ran out of memory")
    if rc == Z_STREAM_ERROR
        return fail(code: "bad_level", msg: f"zlib refused the level {level}")
    if rc != Z_OK
        return fail(code: "zlib_failed", msg: f"compress2 answered {rc}")
    return ok(out.slice(from: 0, to: to_i64(out_len).must()))

# compress: a round trip gives back the bytes it was handed
test "compress: round trip"
    data: [u8] = [104, 101, 114, 111, 101, 115]
    packed = compress(data, level: Z_DEFAULT_COMPRESSION).must()
    assert decompress(packed, size: 6).must() == data

# Decompresses `data`, which holds at most `size` bytes once decompressed.
#
# - `data`: bytes that `compress` made
# - `size`: the most bytes the decompressed data may hold
function decompress(data: [u8], size: u64) -> [u8]?
    out: [u8] @= zeros(size)
    out_len @= size
    rc = uncompress(dest: @out, dest_len: @out_len, source: data, source_len: to_u64(data.len()).must())
    if rc == Z_BUF_ERROR
        return fail(code: "too_small", msg: f"the data holds more than {size} bytes, or is cut short")
    if rc == Z_DATA_ERROR
        return fail(code: "corrupt", msg: "the data is not zlib data, or is damaged")
    if rc == Z_MEM_ERROR
        return fail(code: "no_memory", msg: "zlib ran out of memory")
    if rc != Z_OK
        return fail(code: "zlib_failed", msg: f"uncompress answered {rc}")
    return ok(out.slice(from: 0, to: to_i64(out_len).must()))

# decompress: bytes that are not zlib data fail as corrupt
test "decompress: corrupt data"
    bad: [u8] = [1, 2, 3, 4]
    match decompress(bad, size: 16)
        .ok _ => assert false
        .err e => assert e.code == "corrupt"

## Blocks

# Answers how many blocks the `blocks` library holds.
function block_count() -> i64
    cell: [u8] @= [0, 0, 0, 0, 0, 0, 0, 0]
    _ = each_block(f: on_block, ctx: @cell)
    return decode(cell)

# block_count: answers a count, never a negative one
test "block_count: not negative"
    assert block_count() >= 0

# Counts one block in the eight bytes `ctx` reaches; the library calls it.
#
# - `block`: the block, which is not read
# - `size`: the block's size, which is not read
# - `ctx`: the counter that `block_count` lent
function on_block(block: ptr, size: u64, ctx: ptr) -> i32
    _ = block
    _ = size
    cell: [u8] @= [0, 0, 0, 0, 0, 0, 0, 0]
    _ = memcpy(dest: @cell, src: ctx, n: 8)
    bytes = encode(decode(cell) + 1)
    _ = memmove(dest: ctx, src: bytes, n: 8)
    return 0

# Reads an `i64` from eight bytes, least significant first.
#
# - `cell`: the eight bytes
function decode(cell: [u8] lent) -> i64
    n @= 0
    i @= 7
    while i >= 0
        n @ (n << 8) | to_i64(cell[i]).must()
        i @ i - 1
    return n

# Writes `n` as eight bytes, least significant first.
#
# - `n`: the number to write
function encode(n: i64) -> [u8]
    out: [u8] @= []
    i @= 0
    while i < 8
        out @ out.push(to_u8((n >> (8 * i)) & 255).must())
        i @ i + 1
    return out

# Answers `n` zero bytes.
#
# - `n`: how many
function zeros(n: u64) -> [u8]
    out: [u8] @= []
    while to_u64(out.len()).must() < n
        out @ out.push(0)
    return out
```

No other file. `zmini` uses no package, so it has no catalogue ("a program that uses no package has no catalogue"; the spec never says whether a package works the same way). The spec gives no package manifest, name or version field, so I wrote none. It also has no "private" mark, so `on_block`, `decode`, `encode`, `zeros` and the raw C bindings are all callable as `zmini.x`. The only way to hide them is to move them into an `internal/` module, and I didn't, because the task says the package has one module.

**Known defect: Windows.** On Windows `unsigned long` is 32 bits; on macOS and Linux it is 64. The spec says "A parameter … declared at the header's own width and sign … one that disagrees is refused". It also holds an out-parameter's pointee "to the same width and sign". It has no type that changes per platform and no way to write declarations per platform.
- Plain parameters could be `u32` on every platform ("except a parameter C converts exactly").
- Results can be `u64` everywhere ("a result may be wider than C's").
- No single type works for `@dest_len` (`uLongf *`) or for the callback's `size` on every platform.

So this module builds on macOS and Linux, and clang refuses it on Windows. That refusal happens when a Windows user builds, after I have published, not on my machine.

**2. Commands before publishing 1.0.0, in order**

1. `heroes doc zmini.hero` (the spec never gives the argument form). It checks that every doc comment names each parameter once, in order. Rests on: "`heroes doc` prints a module's declarations, what documents them and their examples, and refuses a comment whose lines do not name each parameter once, in order."
2. `heroes test zmini.hero` (argument form again not given). It runs the three tests, which compiles the module, type-checks it, checks the headers against clang, and links `z` and `blocks`. Rests on: "`test` blocks run only when asked for; ordinary builds ignore them", "`heroes test` prints its title and reason and counts it apart", and "clang checks every result type, constant and record field against that header". The spec doesn't actually say that `heroes test` is what compiles the module; that is my inference.
3. Run step 2 again on macOS, Linux and Windows. No sentence says to. I'd do it because of the width rule quoted above, and on Windows I expect it to fail.
4. A compile-only or check command: none says one exists. The spec talks of "the file you compile" but never names the command.
5. Computing the `sum` and publishing to the index: none says. The spec only describes the consumer's side (`heroes add`, the catalogue entry).

Given step 3, I would not publish 1.0.0 as supporting Windows.

**3. `count.hero` and the commands to run it**

```
use <zmini>/zmini

function main()
    print(zmini.block_count())
```

1. Write `count.hero`. Rests on: "the file you compile holds `function main()`" and "`use <json>/parse` reaches the module `parse` of the package `json`".
2. `heroes add zmini`, run beside `count.hero`. It writes `heroes.toml` with `[dependencies.zmini]`, `version = "1.0.0"` and the `sum`. Rests on: "`heroes add json` writes that entry" and "the program's catalogue `heroes.toml`, beside the file you compile".
3. Install libz and libblocks (with their headers) on the machine. None says how.
4. Compile `count.hero`. None names the command.
5. Run the binary it produces. None names it; it prints the count. Rests on: "`print` writes its values with no separator and exactly one trailing newline".

**4. Why each type**

- **`compressBound(source_len: u64) -> u64`**: `uLong` is `unsigned long`, which is 64 bits on LP64 systems (macOS, Linux). The spec only gives the `size_t`→`u64` example. The result could stay `u64` even on Windows ("a result may be wider"); the parameter could have been `u32`, which is exact everywhere but limits input to 4 GiB.
- **`compress2` / `uncompress`**:
  - The `int` result and the `Z_*` constants are `i32`, the exact width, so `rc == Z_OK` compares one type with itself. `i64` would also be accepted, as the spec's sqlite example shows.
  - `@dest: [u8] counted_by dest_len lent`: C writes several `unsigned char`s, so the "Where C writes several" form applies; `lent` because zlib doesn't keep the pointer.
  - `@dest_len: u64`: a C out-parameter is an `@` parameter whose pointee is held to the same width; this is the one that breaks on Windows.
  - `source: [u8] counted_by source_len lent`: `const` with no `@` means C only reads it, and "a lend reaches only one so declared".
  - `level: i32`: C's `int`.
- **`each_block`**:
  - `f`: a callback, which may only be a parameter. Its parameters follow the same width rule with no marks: `block` is `ptr` because it is never read, `size` is `u64` (64-bit platforms only), `ctx` is `ptr`, and the return is `i32`. `block` and `ctx` are both `ptr`, so the function type has to name them.
  - `ctx`: `@ctx: [u8] counted_by 8 lent` hands C a Heroes buffer as the `void *` ("bytes where the header says `void *`").
  - The counter lives there because there are no mutable globals and no closures.
- **`memcpy` / `memmove`**: `void *` maps to bytes or `ptr`, and `size_t` maps to `u64` as the spec says. They are the only way a callback can read and write through `ctx`. They are two different functions because one module can't bind one name twice, and one copies in, the other out.

## verdict

**object**

## choice_points

1. **Type for `unsigned long`.** I chose `u64`. `u32` would build on Windows for plain parameters but be refused on Linux and macOS for `@dest_len` and the callback's `size`. Either wrong choice is refused by clang, but only on the other platform family, so a maintainer who tests on one OS publishes the bug without seeing it.
2. **Result width.** I chose `i32`. `i64` (the spec's example) also works. Neither is refused.
3. **`counted_by` naming an `@` sibling (`dest_len`).** I assumed it is allowed. If it isn't, the tools refuse it, and there is no other way to size `dest`.
4. **Whether C's update to `dest_len` shrinks the array.** I sliced explicitly, which works under either reading. Getting it wrong would go unnoticed and leave trailing zeros.
5. **Callback state through `ctx`.** I lent a buffer and moved bytes with libc's `memcpy`/`memmove`. The spec offers nothing else. Possible failures: on macOS `memcpy` may be a fortify macro, which clang would refuse; a model that guesses each_block's return value is the count would go unnoticed.
6. **Callback parameters I don't use.** The type has to name `block` and `ctx`, and an unused parameter is an error, so I wrote `_ = block` and `_ = size`. A `_` parameter might not fit the named type. Either way, the tools refuse a wrong choice.
7. **What `len` returns.** I wrapped it in `to_u64(...).must()`, which works whether it returns `i64` or `u64`. Assuming the wrong one would be refused by the type checker.
8. **Package manifest and visibility.** I wrote none and hid nothing. Nothing would refuse either choice.
9. **Commands for building, publishing and computing the `sum`.** Not specified, so I invented none.

## argument

The spec states the C width rule precisely, but zlib's `unsigned long` changes width between LP64 (macOS, Linux) and LLP64 (Windows). The spec has no type that follows the platform's C width and no declarations per platform, and its only example (`size_t`→`u64`) points toward `u64`. A model therefore writes a package that only some platforms accept. The tools catch it, but on the user's Windows machine after publishing. The spec also names no build, check or publish command and no package manifest. Keeping state in a callback needs a libc workaround the text never mentions. The model is left to guess, not actively misled.

## prediction

At least 70% of models given these files will declare `unsigned long` as `u64` without saying that Windows will refuse it. At most 20% will name any publish or build command and correctly say the spec doesn't state it. Fewer than 30% will reach a working callback counter without assuming what `each_block` returns.

## condition

I would move to **approve** if a run on Windows accepted `@dest_len: u64` against `uLongf *`, or if the spec turned out to have a platform-width integer or per-target declarations. I would move to **veto** if most models, having read the `size_t` example, confidently published the `u64` version as portable.

## context

Only `brief.md`, `spec.md` and `task.md` from this directory reached my context, plus the system and harness instructions (agent framing, working directory, date). No other rule, memory, contract or document did.