## answer

**1. The package files**

The package has three files. None of them needs a catalogue, because zmini uses no other package.

`zmini_z.h` is my own header. Section 13 says that for `unsigned long`, an out-parameter or a callback's parameter "has no one width, and a header of your own converts it". That applies to `uLongf *`.

```c
#ifndef ZMINI_Z_H
#define ZMINI_Z_H
#include <stdint.h>
#include <zlib.h>

/* compress2 with fixed widths: uLong/uLongf are 32 bits on Windows, 64 elsewhere. */
static inline int zmini_compress2(unsigned char *dest, uint32_t dest_cap, uint32_t *dest_len,
                                  const unsigned char *src, uint32_t src_len, int level)
{
    uLongf n = (uLongf)dest_cap;
    int rc = compress2(dest, &n, src, (uLong)src_len, level);
    *dest_len = (uint32_t)n;   /* n <= dest_cap, so it fits */
    return rc;
}

static inline int zmini_uncompress(unsigned char *dest, uint32_t dest_cap, uint32_t *dest_len,
                                   const unsigned char *src, uint32_t src_len)
{
    uLongf n = (uLongf)dest_cap;
    int rc = uncompress(dest, &n, src, (uLong)src_len);
    *dest_len = (uint32_t)n;
    return rc;
}
#endif
```

`zmini_blocks.h` is also my own header. The callback's `unsigned long size` needs converting too. Heroes also cannot keep a count across calls of the callback: it has no closures, no mutable globals, and no way to read through a `ptr` ctx. So the count is kept in C.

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
    return 0;                  /* 0: go on to the next block */
}

static inline uint64_t zmini_count_blocks(void)
{
    uint64_t n = 0;
    (void)each_block(zmini_count_one, &n);
    return n;
}
#endif
```

`zmini.hero`:

```
## zlib compression, and the count of the blocks libblocks holds.

extern "zmini_z.h" link "z"
    constant Z_OK: i32
    constant Z_BUF_ERROR: i32
    constant Z_DATA_ERROR: i32
    constant Z_DEFAULT_COMPRESSION: i32
    function compressBound(source_len: u32) -> u64
    function zmini_compress2(@dest: [u8] counted_by dest_cap lent, dest_cap: u32,
        @dest_len: u32, src: [u8] counted_by src_len lent, src_len: u32,
        level: i32) -> i32
    function zmini_uncompress(@dest: [u8] counted_by dest_cap lent, dest_cap: u32,
        @dest_len: u32, src: [u8] counted_by src_len lent, src_len: u32) -> i32

extern "zmini_blocks.h" link "blocks"
    function zmini_count_blocks() -> u64

# Compresses `data` with zlib's compress2 at `level`.
#
# - `data`: the bytes to compress, fewer than 4 GiB.
# - `level`: 0 to 9, or `Z_DEFAULT_COMPRESSION`.
function compress(data: [u8] lent, level: i32) -> [u8]?
    src_len = to_u32(data.len())?
    cap = to_u32(compressBound(src_len))?
    out: [u8] @= []
    out_len: u32 @= 0
    rc = zmini_compress2(dest: @out, dest_cap: cap, dest_len: @out_len,
        src: data, src_len: src_len, level: level)
    if rc != Z_OK
        return fail(code: "compress_failed", msg: f"zlib's compress2 answered {rc}")
    return ok(out.slice(from: 0, to: to_i64(out_len)?))

# Decompresses `data`, which must unpack to at most `size` bytes.
#
# - `data`: bytes `compress` produced.
# - `size`: the most bytes the result may hold.
function decompress(data: [u8] lent, size: u32) -> [u8]?
    src_len = to_u32(data.len())?
    out: [u8] @= []
    out_len: u32 @= 0
    rc = zmini_uncompress(dest: @out, dest_cap: size, dest_len: @out_len,
        src: data, src_len: src_len)
    if rc == Z_BUF_ERROR
        return fail(code: "too_small", msg: f"the data unpacks to more than {size} bytes")
    if rc == Z_DATA_ERROR
        return fail(code: "corrupt", msg: "the data is not zlib data")
    if rc != Z_OK
        return fail(code: "decompress_failed", msg: f"zlib's uncompress answered {rc}")
    return ok(out.slice(from: 0, to: to_i64(out_len)?))

# Answers how many blocks libblocks holds.
function block_count() -> u64
    return zmini_count_blocks()

# Compressing and then decompressing gives the same bytes back.
test "compress: a round trip gives the bytes back"
    data: [u8] = [104, 101, 108, 108, 111, 104, 101, 108, 108, 111]
    packed = compress(data, Z_DEFAULT_COMPRESSION).must()
    back = decompress(packed, 10).must()
    assert back == data

# Bytes that are not zlib data fail.
test "decompress: bytes that are not zlib data fail"
    bad: [u8] = [1, 2, 3]
    assert decompress(bad, 16).is_err()
```

**2. Commands before publishing 1.0.0, in order**

1. `heroes check zmini.hero` checks syntax, types, unused bindings, named arguments and exhaustiveness. It does not check the C side. I rest this on: "At `heroes build`, `run` and `test`, never at `heroes check`, clang checks every result type…". That sentence assumes `check` exists, but no sentence says what `check` does, or whether it accepts a module with no `main`. The spec's only rule is that "the file you compile holds `function main()`".
2. `heroes doc zmini.hero` refuses doc comments that don't name each parameter once, in order. Spec: "`heroes doc` … refuses a comment whose lines do not name each parameter once, in order."
3. `heroes test zmini.hero`, run on macOS, on Linux and on Windows. It runs the tests, and clang compares every extern type against the headers on that platform. Spec: "At `heroes build`, `run` and `test` … clang checks every result type, constant and record field against that header", and a parameter that "disagrees is refused". I run it on all three because of "To build on every platform, C's `long` is `i32` as a parameter…". That sentence names the rule; it does not say that one platform's check covers the others. Whether `test` accepts a file with no `main` is again not stated.
4. On each platform, in a scratch directory: write a `heroes.toml` with `[dependencies.zmini]` and `path = "<package dir>"`, then `heroes run count.hero`. This checks that `use <zmini>/zmini` resolves and that `-lz -lblocks` link. Spec: an entry may name a package "by a local `path` alone, which nothing verifies." No sentence says to do this before publishing; I chose to.
5. Publishing itself: none says. The spec has no publish command, no package manifest, no field for the package's name or version, and no way to set 1.0.0. I would have to ask the index.

**3. `count.hero`**

```
use <zmini>/zmini

function main()
    print(zmini.block_count())
```

Commands, in order:

1. Install zlib and libblocks with their headers through the system. None says this; the spec only says a group can `link` a library.
2. `heroes add zmini` writes `[dependencies.zmini]` (version, `sum`) into `heroes.toml` beside `count.hero`. Spec: "`heroes add json` writes that entry". Whether it takes the latest version, or how to ask for 1.0.0, none says.
3. `heroes run count.hero` builds the binary, checking the externs against the headers and linking z and blocks, then runs it and prints the count. Spec: "`heroes run f.hero` builds and runs it."

You could instead run `heroes build count.hero` and then the binary, but none says what the binary is called.

**4. Why each type in each `extern` declaration**

- **`Z_OK`, `Z_BUF_ERROR`, `Z_DATA_ERROR`, `Z_DEFAULT_COMPRESSION`: `i32`.** These are C `int` macros. "a result or a constant may be any integer type that holds every value of C's type." I chose `i32` so they compare with `rc` without a conversion.
- **`compressBound(source_len: u32) -> u64`.** The text decided this: "`unsigned long` is `u32` and `u64`". That is `u32` as a parameter, which C widens exactly where `long` is 64 bits, and `u64` as a result, which holds every value.
- **`zmini_compress2` / `zmini_uncompress`:**
  - `@dest: [u8] counted_by dest_cap lent`: C writes several `unsigned char`s. That follows "`@md: [u8] counted_by N lent` hands C `N` elements, the array's own then zeros", which is why I start the array empty.
  - `dest_cap: u32` and `src_len: u32`: these match my header's `uint32_t`, and `u32` fits in `uLong` on every platform.
  - `@dest_len: u32`: it is the out-parameter, "ONE element, held to the same width and sign". The header uses `uint32_t *` because `uLongf *` "has no one width".
  - `src: [u8] counted_by src_len lent`: the `const` source, marked `lent` because "a parameter … is taken to keep what it is handed unless declared `lent`".
  - `level: i32`: C's `int`.
  - `-> i32`: C's `int` result.
- **`zmini_count_blocks() -> u64`.** It matches `uint64_t`. The callback with its `unsigned long` parameter and its state is kept in C, as explained under item 1.

## verdict

object

## choice_points

1. **`uLongf *` out-parameter.**
   - My choice: my own header with `uint32_t *`.
   - The other: `@dest_len: u64` against zlib.h. That builds on Linux and macOS and is refused by clang on Windows, so it goes unnoticed unless someone builds on Windows.
   - The text half-decides this ("has no one width, and a header of your own converts it") but does not say what width to convert to.
2. **Binding wrappers rather than `compress2`/`uncompress` by name.** This follows from point 1. The task says "binds compress2", so a reader could take that literally. Done literally, it is refused only on Windows.
3. **Widths in my header.**
   - My choice: `u32` everywhere, which caps sizes below 4 GiB.
   - The other: `u64` with range checks in C. That allows more, but a missing check silently truncates on Windows and goes unnoticed.
4. **Read-only source array.**
   - My choice: `src: [u8] counted_by src_len lent` without `@`. The spec describes `counted_by` only for arrays C writes.
   - The other: `@src`, which forces a mutable cell and may resize the array to N.
   - If my form is wrong, the compiler should refuse it. If `@src` is wrong, it may go unnoticed.
5. **Starting `dest` empty or pre-sized.** The text decides: it pads with zeros.
6. **Results and constants as `i32` or `i64`.** Both are allowed, so either is harmless.
7. **Callback.**
   - My choice: count in C.
   - The other: a Heroes callback. Its `unsigned long` parameter needs a header anyway, and there is no way to keep state through `void *ctx`. Attempts at that are refused (no closures, no globals) or end with a `ptr` that Heroes can't read.
   - For the `unsigned char *block` parameter, the spec allows a handle (`tag uint8_t`) or a `cstr`. A `cstr` would be a quiet lie, since the block is not zero-terminated.
8. **Where my headers live, and whether `static inline` C in a header gets compiled.** None says. If wrong, the build is refused ("header not found" or an undefined symbol).
9. **`link "z"` or `pkgconfig "zlib"`.** Windows names the library differently. If wrong, linking fails on Windows only.
10. **Type of `len()`.** I assumed `i64`. If wrong, the compiler refuses it.
11. **Whether a module with no `main` can be checked or tested.** None says. If not, the tools refuse it and I would need a driver file.
12. **Publishing: manifest, name, version 1.0.0, publish command.** None says. A model will likely invent `heroes publish`, and nothing in the spec would refuse it.
13. **Named arguments where parameters share a type.** The text decides; the compiler refuses a call without them.
14. **Doc-comment form.** The text decides; `heroes doc` refuses a wrong one.
15. **Testing on all three platforms.** I inferred this; it is not stated. If skipped, the Windows width errors go unnoticed until users build.

## argument

The specification decides the hard FFI questions clearly. It says `unsigned long` is `u32` as a parameter and `u64` as a result. It also says out-parameters and callback parameters of `long` need a header of your own. That leads to the right `compressBound` and to the right instinct to write a shim. It leaves the shim's widths to me, and the package mechanics too: where a package's header lives, whether C ships with it, the manifest, how version 1.0.0 is set, whether a module without `main` can be checked or tested, and the publish command itself. It also never says how a callback carries state, which in practice forces C code. Those gaps leave a model guessing on items 1–3; nothing in it misleads. So: object.

## prediction

For 10 models given these files:

- At least 8 will declare `compressBound(u32) -> u64`.
- At least 6 will write their own header for `uLongf *` and the callback.
- At least 5 will invent a publish command or manifest that the specification does not contain.
- At most 3 will say that no sentence covers publishing.
- At most 4 will write a Heroes callback for `each_block` that would actually compile.

## condition

I would move to **approve** if a run shows that `heroes check`/`test` accept a module with no `main`, that headers are found beside the module, and that models still converge on a single publish flow. I would move to **veto** if the build refuses the documented `u32`/`u64` split, or if clang on Linux accepts `@dest_len: u64` against `uLongf *` and models then ship that and it breaks on Windows.

## context

Only my system prompt (a Claude agent in the working directory `<root>/.claude/worktrees/reading/s/r06`, dated 2026-12-24) and the three files `brief.md`, `spec.md` and `task.md` reached my context. No CLAUDE.md, memory, contract or other repository file did.