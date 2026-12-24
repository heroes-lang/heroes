# Report: `zmini` against the Heroes specification

## answer

### 1. The package files

The specification says a C `unsigned long` is `u32` as a parameter and `u64` as a result. It also says "a field, an out-parameter, an array, or a callback's parameter or result of either has no one width, and a header of your own converts it." Two places in this task hit that rule: the `uLongf *` destination length in `compress2` and `uncompress`, and the `unsigned long size` parameter of the `each_block` callback. So the package needs two small C headers of its own. Each group names one of these headers and still links `z` or `blocks`.

The package has three files, all at the package root:

- `zmini.hero`
- `zmini_zlib.h`
- `zmini_blocks.h`

There is no `heroes.toml`: "a program that uses no package has no catalogue", and the specification gives no manifest format for a package.

**`zmini_zlib.h`**
```c
/* zmini: zlib calls at one width on every platform. uLong / uLongf are
   32 bits on Windows and 64 on macOS and Linux, so they never reach Heroes. */
#ifndef ZMINI_ZLIB_H
#define ZMINI_ZLIB_H

#include <stdint.h>
#include <zlib.h>

static inline uLongf zmini_room(uint64_t cap)
{
    /* Never promise zlib more room than uLongf can say; telling it less is safe. */
    if (cap > (uint64_t)(uLongf)-1)
        return (uLongf)-1;
    return (uLongf)cap;
}

static inline int zmini_compress2(uint8_t *dest, uint64_t dest_cap, uint64_t *dest_len,
                                  const uint8_t *src, uint32_t src_len, int level)
{
    uLongf n = zmini_room(dest_cap);
    int r = compress2(dest, &n, src, (uLong)src_len, level);
    *dest_len = (uint64_t)n;
    return r;
}

static inline int zmini_uncompress(uint8_t *dest, uint64_t dest_cap, uint64_t *dest_len,
                                   const uint8_t *src, uint32_t src_len)
{
    uLongf n = zmini_room(dest_cap);
    int r = uncompress(dest, &n, src, (uLong)src_len);
    *dest_len = (uint64_t)n;
    return r;
}

#endif
```

**`zmini_blocks.h`**
```c
/* zmini: each_block with a callback whose size has one width everywhere. */
#ifndef ZMINI_BLOCKS_H
#define ZMINI_BLOCKS_H

#include <stdint.h>
#include <blocks.h>

typedef int (*zmini_block_fn)(uint8_t *block, uint64_t size, void *ctx);

struct zmini_block_call {
    zmini_block_fn f;
    void *ctx;
};

static int zmini_block_trampoline(unsigned char *block, unsigned long size, void *ctx)
{
    struct zmini_block_call *c = (struct zmini_block_call *)ctx;
    return c->f(block, (uint64_t)size, c->ctx);
}

/* Calls f once per block, handing it count as its ctx; answers each_block's result. */
static inline int zmini_each_block(zmini_block_fn f, int64_t *count)
{
    struct zmini_block_call c = { f, (void *)count };
    return each_block(zmini_block_trampoline, &c);
}

/* Adds one to the int64_t that ctx points at. */
static inline void zmini_count_one(void *ctx)
{
    *(int64_t *)ctx += 1;
}

#endif
```

**`zmini.hero`**
```
# zmini: zlib compression, and the blocks library's block count.

## zlib

extern "zmini_zlib.h" link "z"
    constant Z_OK: i32
    constant Z_DEFAULT_COMPRESSION: i32
    function compressBound(source_len: u32) -> u64
    function zmini_compress2(@dest: [u8] counted_by dest_cap lent,
        dest_cap: u64,
        @dest_len: u64,
        src: [u8] counted_by src_len lent,
        src_len: u32,
        level: i32) -> i32
    function zmini_uncompress(@dest: [u8] counted_by dest_cap lent,
        dest_cap: u64,
        @dest_len: u64,
        src: [u8] counted_by src_len lent,
        src_len: u32) -> i32

## blocks

extern "zmini_blocks.h" link "blocks"
    record Block tag uint8_t
    function zmini_each_block(f: (function(Block, u64, ptr) -> i32),
        @count: [i64] counted_by 1 lent) -> i32
    function zmini_count_one(ctx: ptr lent)

# Compresses bytes with zlib.
#
# - `data`: the bytes to compress, fewer than 4 GiB, else `does_not_fit`.
# - `level`: 0 to 9, or `Z_DEFAULT_COMPRESSION`.
function compress_bytes(data: [u8] lent, level: i32) -> [u8]?
    src_len = data.len().to_u32()?
    cap = compressBound(src_len)
    out: [u8] @= []
    out_len: u64 @= 0
    rc = zmini_compress2(dest: @out, dest_cap: cap, dest_len: @out_len,
        src: data, src_len: src_len, level: level)
    if rc != Z_OK
        return fail(code: "zlib_error", msg: f"compress2 answered {rc}")
    return ok(out.slice(from: 0, to: out_len.to_i64()?))

# Uncompresses bytes that `compress_bytes` made.
#
# - `data`: the compressed bytes, fewer than 4 GiB, else `does_not_fit`.
# - `size`: at least the uncompressed length, else `zlib_error`.
function uncompress_bytes(data: [u8] lent, size: u64) -> [u8]?
    src_len = data.len().to_u32()?
    out: [u8] @= []
    out_len: u64 @= 0
    rc = zmini_uncompress(dest: @out, dest_cap: size, dest_len: @out_len,
        src: data, src_len: src_len)
    if rc != Z_OK
        return fail(code: "zlib_error", msg: f"uncompress answered {rc}")
    return ok(out.slice(from: 0, to: out_len.to_i64()?))

function count_one(_: Block, _: u64, ctx: ptr) -> i32
    # each_block's callback: counts one block and asks for the next.
    zmini_count_one(ctx)
    return 0

# Answers how many blocks the blocks library holds.
function count_blocks() -> i64
    count: [i64] @= [0]
    # count_one always answers 0, so each_block's own result says nothing here.
    _ = zmini_each_block(count_one, @count)
    return count[0]

# compress_bytes: a round trip gives back the bytes that went in.
test "compress_bytes: round trip"
    data: [u8] = [104, 101, 108, 108, 111, 0, 1, 2, 255]
    packed = compress_bytes(data, Z_DEFAULT_COMPRESSION).must()
    assert uncompress_bytes(packed, 9).must() == data

# uncompress_bytes: too small a size is an error, not an overrun.
test "uncompress_bytes: too small"
    data: [u8] = [1, 2, 3, 4, 5, 6, 7, 8]
    packed = compress_bytes(data, 9).must()
    assert uncompress_bytes(packed, 2).is_err()

# count_blocks: the library answers a count.
test "count_blocks: never negative"
    assert count_blocks() >= 0
```

### 2. Commands before publishing 1.0.0, in order

1. **`heroes check zmini.hero`.** I expect this to check syntax, types, unused bindings, missing named arguments and so on, without clang. No sentence says what `check` does. The only sentence that names it is "At `heroes build`, `run` and `test`, never at `heroes check`, clang checks every result type, constant and record field against that header", which tells me only what it does **not** check. No sentence says whether a module without `main` can be checked at all.
2. **`heroes doc zmini.hero`.** This checks that every doc comment names each parameter once, in order. I rest it on: "`heroes doc` prints a module's declarations, what documents them and their examples, and refuses a comment whose lines do not name each parameter once, in order."
3. **`heroes test zmini.hero`, once on each of macOS, Linux and Windows.** This runs the tests, and clang checks the extern declarations against the headers. I rest it on: "At `heroes build`, `run` and `test`, never at `heroes check`, clang checks every result type, constant and record field against that header". Running it on all three platforms rests on: "To build on every platform, C's `long` is `i32` as a parameter and `i64` as a result or a constant, and `unsigned long` is `u32` and `u64`". A width error shows up only where the widths differ, so Linux and macOS alone would pass a wrong `u64` against `uLongf *`. No sentence says to test on each platform. No sentence says whether `heroes test` accepts a file without `main`, given "the file you compile holds `function main()`".
4. **A consumer check.** I would put `count.hero` (item 3) beside a `heroes.toml` that has `[dependencies.zmini]` with `path = "<package dir>"`, then run `heroes run count.hero`. This checks that the package is reached through `<zmini>/zmini` and that both of its headers are found from another program. I rest it on: "names with its source, exact version and `sum`, or by a local `path` alone, which nothing verifies". No sentence says how a package's own headers are found.
5. **Publishing, writing the version 1.0.0, and computing the `sum`.** No sentence of the specification covers any of these. It names no publish command, no package manifest, no field for the version and no way to compute the sum.

### 3. `count.hero` and the commands to run it

**`count.hero`**
```
use <zmini>/zmini

function main()
    print(zmini.count_blocks())
```

Commands, in order:

1. **Write `count.hero`.**
2. **`heroes add zmini`.** This writes the `[dependencies.zmini]` entry, with version and `sum`, into `heroes.toml` beside `count.hero`. I rest it on: "`heroes add json` writes that entry" and "the program's catalogue `heroes.toml`, beside the file you compile". No sentence says how to ask for exactly 1.0.0.
3. **Make sure zlib and libblocks, with their headers, are installed on the system.** No sentence says this, or where the headers are looked for.
4. **`heroes run count.hero`.** This builds the program (clang checks the headers) and runs it, which prints the number. I rest it on: "`heroes build f.hero` writes its binary, and `heroes run f.hero` builds and runs it." The other route is `heroes build count.hero` and then running the binary, but no sentence names where the binary goes.

### 4. Why each type was chosen

**zlib group**

- **`Z_OK` and `Z_DEFAULT_COMPRESSION: i32`.** "a result or a constant may be any integer type that holds every value of C's type". These are `int` macros, so `i32` holds them, and it compares with the `i32` results without a conversion.
- **`compressBound`:**
  - `source_len: u32`, because "`unsigned long` is `u32`" as a parameter. C widens it exactly on Linux and macOS ("except a parameter C converts exactly").
  - The `-> u64` result, because `unsigned long` is `u64` as a result.
  - Because the parameter is `u32`, the input is capped at 4 GiB, which I check with `to_u32()?`.
- **`zmini_compress2` and `zmini_uncompress`.** These exist because "an out-parameter … has no one width, and a header of your own converts it", and `uLongf *` is such an out-parameter.
  - `@dest: [u8] counted_by dest_cap lent`: C writes several bytes, so the rule "`@md: [u8] counted_by N lent` hands C N elements"; `lent` because C does not keep it.
  - `dest_cap: u64`: the sibling that says how many, `uint64_t` in my header.
  - `@dest_len: u64`: an out-parameter is `@`, "ONE element, held to the same width" as `uint64_t *`.
  - `src: [u8] counted_by src_len lent` without `@`: the source is `const`, so C only reads it.
  - `src_len: u32`: zlib's `uLong` holds a `u32` on every platform, so my header widens it exactly.
  - `level: i32`: "`i32` where C says int".
  - The `-> i32` result: an `int`.

**blocks group**

- **`record Block tag uint8_t`.** In a callback's parameters "another pointer [is] a `cstr` or a handle", and "`tag uint8_t` is `unsigned char *`".
- **The callback `f: (function(Block, u64, ptr) -> i32)`:**
  - `u64` because the callback's `unsigned long` "has no one width", so my header converts it to `uint64_t`.
  - `ptr` because "`ptr` being `void *` alone there".
  - `i32` for C's `int`.
  - There are no parameter names because the three types differ.
- **`@count: [i64] counted_by 1 lent`.** This gives C one `int64_t` that it writes during the call, and only during it (`lent`). Heroes has no closures and no mutable globals, so this is the only place to keep the count.
- **The `-> i32` result.** C's `int`.
- **`zmini_count_one(ctx: ptr lent)`.** C's `void *`. It is `lent` because C does not keep it, and it has no `->` because the C function returns `void` (`()`).

## verdict

**object**

## choice_points

1. **The `uLongf *` out-parameter.** I put it through my own header, as `uint64_t *` / `@u64`.
   - Other choice: `@dest_len: u64` directly against `zlib.h`.
   - Effect: it passes on macOS and Linux and is refused by clang only on a Windows build or test. If the publisher tests only on Linux it goes unnoticed.
   - The text decided this; the task's wording "binds … compress2 and uncompress" pulls the other way.
2. **The callback's `unsigned long size`.** I used a C trampoline in my header.
   - Other choice: `u64` or `u32` directly.
   - Effect: refused, but only on the platform whose width disagrees, if the tools check callback types at all. The text does not say whether clang checks callback parameters, so this may go unnoticed. The text decided the rule, and I decided the trampoline.
3. **`compressBound` bound directly, with a `u32` parameter.**
   - Other choice: `u64`. That is refused on Windows only.
   - The text decided this.
4. **Wrapper headers written as `static inline` functions.**
   - Other choice: a `.c` file. The specification has no way to compile one, so it would likely fail to link.
   - I decided this; the text is silent.
5. **Where the counter lives.** I used `[i64] counted_by 1 lent` with `@`, plus a C function that increments it.
   - Other choices:
     - A record of the group lent with `@`, which works the same.
     - A `nullptr` context and no count, which is impossible without globals.
     - A C-side counter.
   - A wrong choice here is refused (closures and globals do not exist).
   - I decided this.
6. **`void *ctx` in `each_block`.** It reaches Heroes only as the callback's `ptr`. My header retypes the outer parameter as `int64_t *`, because "bytes where the header says `void *`" would force `[u8]`.
   - I decided this.
7. **The source buffer, as `[u8] counted_by … lent` without `@`.**
   - Other choice: `@src`, which would hand C a writable place it does not need.
   - The text half-decided this; the grammar allows both, and a wrong choice goes unnoticed.
8. **The result of `each_block`.** I discarded it with `_ =`, because its meaning is not stated.
   - Other choice: fail when it is nonzero.
   - A wrong choice goes unnoticed.
9. **Heroes function names, `compress_bytes` rather than `compress`/`uncompress`.** I avoided possible clashes with C symbols in the generated code.
   - The text is silent on name mangling; a clash would show up at link time, if ever.
10. **The return type of `len`.** It is unstated. I wrapped it with `to_u32()?` and `to_i64()?`, which work on any integer type. I also assumed `slice` takes `i64`.
    - A wrong guess is refused at compile time.
11. **Constants typed `i32`.**
    - Other choice: `i64`, which is also allowed but then cannot be compared with the `i32` results; refused.
12. **Tests in a module without `main`.** The text is silent, and a refusal would be told by the tools.
13. **No package manifest and no version written anywhere.** The text is silent. Nothing would refuse a wrong guess, and the index would decide.
14. **Publishing steps and checking on each platform.** The text is silent. A missed platform goes unnoticed until a user builds there.

## argument

The specification decides the hard part correctly and plainly. It says `unsigned long` is `u32` as a parameter and `u64` as a result. It says out-parameters and callback parameters "have no one width" and need a header of your own. That drives the main design, and a model that reads it carefully gets the types right. But much is left to guess:

- how such a header's C code is compiled (only `static inline` works without new machinery);
- how a package declares its name and version, how it is published, and how its `sum` is made;
- whether `check`, `test` or `doc` accept a module without `main`;
- how a package's headers are found;
- what type `len` returns.

The width error itself can pass unnoticed on Linux and macOS. That makes this "object", not "approve".

## prediction

Of models given these same files:

- At least 60% will route the `uLongf *` out-parameter through a header of their own.
- Fewer than 40% will also convert the callback's `unsigned long` through such a header.
- Fewer than 25% will use both conversions and a working counter passed through the `ctx` pointer.
- More than 70% will name no real publish command, or will invent one.

## condition

I would move to **approve** if a run of these files shows two things:

- at least 70% of models produce a package that builds and passes `heroes test` on Windows as well as Linux;
- the tools accept a module without `main` and a `static inline` wrapper header.

I would move to **veto** if more than 50% of models bind `uLongf *` directly as `@u64` and the tools accept it on Windows without complaint, because that would mean the text misled them.

## context

Only the harness system prompt reached my context. It said I am a Claude agent, gave the working directory and the date, and told me how to call tools. Apart from that, I read only `brief.md`, `task.md` and `spec.md`. No other instruction, rule, contract, memory or document reached me.