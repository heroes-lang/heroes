# Report: the `zmini` task, done against `spec.md` alone

## answer

### 1. `zmini.hero` and the other files the package needs

The spec forces one design choice here. §13 says: "C's `long` is `i32` as a parameter and `i64` as a result or a constant, and `unsigned long` is `u32` and `u64`; a field, an out-parameter, an array, or a callback's parameter or result of either has no one width, and a header of your own converts it."

That rule hits the task in two places:
- **The zlib out-parameters.** `compress2` and `uncompress` both take a `uLongf *` destination length, which is an out-parameter of `unsigned long`.
- **The blocks callback.** The callback's `unsigned long size` is a callback parameter of `unsigned long`.

So neither can be bound straight from `zlib.h` or `blocks.h`. The package ships two headers of its own, and the module's two groups sit over them. Each header includes the real library header.

There is a second problem with the callback. A Heroes callback can only reach its `void *ctx` as an opaque `ptr`. Heroes has no closures, anonymous functions or mutable globals, so a Heroes callback has nowhere to keep a count. The counting therefore has to happen in C, and the module binds a function that returns the count.

**`zmini_zlib.h`**
```c
#ifndef ZMINI_ZLIB_H
#define ZMINI_ZLIB_H
#include <stdint.h>
#include <limits.h>
#include <zlib.h>

/* Returned when a length does not fit this platform's unsigned long. */
#define ZMINI_TOO_LARGE (-100)

static inline int zmini_compress2(unsigned char *dest, uint64_t dest_cap, uint64_t *dest_len,
                                  const unsigned char *src, uint64_t src_len, int level)
{
    if (src_len > ULONG_MAX) return ZMINI_TOO_LARGE;
    uLongf n = dest_cap > ULONG_MAX ? (uLongf)ULONG_MAX : (uLongf)dest_cap;
    int rc = compress2(dest, &n, src, (uLong)src_len, level);
    *dest_len = (uint64_t)n;
    return rc;
}

static inline int zmini_uncompress(unsigned char *dest, uint64_t dest_cap, uint64_t *dest_len,
                                   const unsigned char *src, uint64_t src_len)
{
    if (src_len > ULONG_MAX) return ZMINI_TOO_LARGE;
    uLongf n = dest_cap > ULONG_MAX ? (uLongf)ULONG_MAX : (uLongf)dest_cap;
    int rc = uncompress(dest, &n, src, (uLong)src_len);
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
    (void)block; (void)size;
    *(uint64_t *)ctx += 1;
    return 0;
}

static inline uint64_t zmini_count_blocks(void)
{
    uint64_t n = 0;
    (void)each_block(zmini_count_one, &n);
    return n;
}
#endif
```

**`zmini.hero`**
```
## zlib compression and the blocks library, on every platform.

extern "zmini_zlib.h" link "z"
    constant Z_OK: i32
    constant Z_BUF_ERROR: i32
    constant Z_MEM_ERROR: i32
    constant Z_DATA_ERROR: i32
    constant Z_DEFAULT_COMPRESSION: i32
    constant ZMINI_TOO_LARGE: i32
    function compressBound(source_len: u32) -> u64
    function zmini_compress2(@dest: [u8] counted_by dest_cap lent, dest_cap: u64, @dest_len: u64 lent, src: [u8] counted_by src_len lent, src_len: u64, level: i32) -> i32
    function zmini_uncompress(@dest: [u8] counted_by dest_cap lent, dest_cap: u64, @dest_len: u64 lent, src: [u8] counted_by src_len lent, src_len: u64) -> i32

extern "zmini_blocks.h" link "blocks"
    function zmini_count_blocks() -> u64

# Compresses `data` into zlib's format at `level`.
#
# - `data`: the bytes to compress, fewer than 4 GiB.
# - `level`: 0 to 9, or `Z_DEFAULT_COMPRESSION`.
function pack(data: [u8], level: i32) -> [u8]?
    bound = compressBound(to_u32(data.len())?)
    out: [u8] @= []
    out_len: u64 @= 0
    rc = zmini_compress2(dest: @out, dest_cap: bound, dest_len: @out_len,
        src: data, src_len: to_u64(data.len())?, level: level)
    if rc != Z_OK
        return fail(code: z_code(rc), msg: f"compress2 answered {rc}")
    return ok(out.slice(from: 0, to: to_i64(out_len)?))

# Uncompresses `data`, which `pack` made from `size` bytes.
#
# - `data`: the compressed bytes.
# - `size`: the length of the original bytes.
function unpack(data: [u8], size: u64) -> [u8]?
    out: [u8] @= []
    out_len: u64 @= 0
    rc = zmini_uncompress(dest: @out, dest_cap: size, dest_len: @out_len,
        src: data, src_len: to_u64(data.len())?)
    if rc != Z_OK
        return fail(code: z_code(rc), msg: f"uncompress answered {rc}")
    return ok(out.slice(from: 0, to: to_i64(out_len)?))

# Answers how many blocks the blocks library holds.
function block_count() -> u64
    return zmini_count_blocks()

# Names a zlib result as a stable error code.
#
# - `rc`: what zlib answered.
function z_code(rc: i32) -> str
    if rc == Z_BUF_ERROR
        return "buffer_too_small"
    if rc == Z_MEM_ERROR
        return "out_of_memory"
    if rc == Z_DATA_ERROR
        return "corrupt_data"
    if rc == ZMINI_TOO_LARGE
        return "too_large"
    return "zlib_error"

# Packing then unpacking gives the bytes back.
test "pack: a round trip gives the bytes back"
    data: [u8] = [104, 101, 108, 108, 111]
    packed = pack(data, Z_DEFAULT_COMPRESSION).must()
    assert unpack(packed, 5).must() == data
```

**Files I would not add:**
- **No `heroes.toml` for the package.** It uses no package. The spec only says "a program that uses no package has no catalogue" and defines no package manifest.
- **No file holding the version.** The spec defines no place to write "1.0.0".

### 2. Commands before publishing 1.0.0, in order

1. **`heroes check zmini.hero`**: type-checks the module, without C. The only sentence that mentions it is "At `heroes build`, `run` and `test`, never at `heroes check`, clang checks every result type, constant and record field against that header". No sentence says what `check` does, or whether it accepts a module with no `main`.
2. **`heroes doc zmini.hero`**: checks that each doc comment names every parameter once, in order. Spec: "`heroes doc` … refuses a comment whose lines do not name each parameter once, in order."
3. **`heroes test zmini.hero`, on macOS, on Linux and on Windows.**
   - It runs the round-trip test, and clang checks every binding against the headers. Spec: "`test` blocks run only when asked for", together with the clang sentence above.
   - It has to run on all three systems because the widths only disagree on some of them. Spec: "To build on every platform, C's `long` is `i32` as a parameter…". No sentence tells me to test on each platform; I inferred it.
   - No sentence says whether `heroes test` needs a `main`.
4. **A `count.hero` from item 3, catalogued with `path = "<dir of zmini>"` and run with `heroes run count.hero` on each platform**: checks that the package links when used from a program. Spec: "or by a local `path` alone, which nothing verifies"; "`heroes run f.hero` builds and runs it."
5. **Publishing itself, setting the version and computing the `sum`**: no sentence describes any of these. There is no publish command in the spec.

### 3. `count.hero` and the commands from file to number

```
use <zmini>/zmini

function main()
    print(zmini.block_count())
```

1. **`heroes add zmini`**: writes `[dependencies.zmini]` with its source, exact version and `sum` into `heroes.toml` beside `count.hero`. Spec: "`heroes add json` writes that entry".
2. **`heroes run count.hero`**: builds the program, which also has clang check the headers and links `z` and `blocks`, then runs it and prints the count. Spec: "`heroes run f.hero` builds and runs it." I could instead run `heroes build count.hero` and then the binary. The spec names no output file ("writes its binary"), so I can't give the binary's name.
3. **Installing zlib and libblocks with their headers**: needed before step 2. No sentence says this, or where the tools look for them.

### 4. Why each type in each `extern` declaration

- **`constant Z_*: i32`**: these are `int` macros. "A result or a constant may be any integer type that holds every value of C's type." I used `i32` rather than `i64` so they compare with the `i32` results without a conversion ("No implicit conversions").
- **`compressBound(source_len: u32) -> u64`**: an `unsigned long` parameter is `u32` and an `unsigned long` result is `u64`, per the portability sentence. The cost is that sources of 4 GiB or more fail with `does_not_fit`.
- **`zmini_compress2` / `zmini_uncompress`** (these replace the direct bindings, which the out-parameter rule forbids):
  - **`@dest: [u8] counted_by dest_cap lent`**: C writes several `unsigned char`s, so this follows the "`@md: [u8] counted_by N lent`" pattern. Passing an empty array is enough: "hands C N elements, the array's own then zeros". `lent` because the wrapper doesn't keep the pointer.
  - **`dest_cap: u64`**: the wrapper's `uint64_t`. "`u64` where it says `size_t`" holds for `uint64_t` the same way. I added a plain-value sibling for `counted_by` to name, so it never has to name an in/out cell.
  - **`@dest_len: u64 lent`**: "A C out-parameter is an `@` parameter … ONE element, held to the same width and sign". `uint64_t *` is fixed-width, which is why the wrapper exists.
  - **`src: [u8] counted_by src_len lent`**: a `const` buffer that C only reads, so no `@`, by analogy with "declared `lent` without `@`, is a pointer to const". The spec writes this only for records.
  - **`src_len: u64`, `level: i32`**: `uint64_t` and `int` ("`i32` where C says int").
  - **`-> i32`**: `int`.
- **`zmini_count_blocks() -> u64`**: returns `uint64_t`. I bound no callback at all, because a callback's `unsigned long` needs a header of your own, and a Heroes callback can't count through an opaque `ctx`.

## verdict

**object**

## choice_points

1. **Binding `compress2`/`uncompress` directly versus through my own header.**
   - I wrapped them.
   - Binding `@destLen: u64` directly is accepted on macOS and Linux, where `unsigned long` is 64 bits. It is refused only when built on Windows. So the tools refuse it, but only on the platform you may not test on.
2. **How a header of my own reaches C** (static inline in a header, a `.c` file, or a library), and **where the tools look for it**.
   - I chose static inline functions in a header shipped in the package root. The spec says nothing on either question.
   - If the header isn't found, the build refuses it. If the tools don't compile header bodies, you get a link error.
3. **Counting in C versus a Heroes callback.**
   - I counted in C.
   - A Heroes callback typed `size: u64` against `unsigned long` is refused on Windows only. A callback that tries to count has no state it can reach, which the type checker refuses.
4. **Keeping the task's "two groups over `zlib.h` and `blocks.h`" versus two groups over my own headers.**
   - I put both groups over my own headers.
   - Three groups (`zlib.h` for `compressBound`, plus wrapper groups) would also work. Nothing is refused either way.
5. **What `counted_by` names.**
   - I added a plain `dest_cap` value.
   - Naming the in/out `@dest_len` is unspecified: after the call, the array might be left at the old or the new length. That can't be seen, and I slice the result defensively anyway.
6. **`counted_by … lent` without `@` for a const source.**
   - I used it. The alternative is `@src`, which needs a mutable cell.
   - Whether it is accepted is unspecified. If it is wrong, it is presumably refused.
7. **`lent` on `@dest_len`.**
   - I added it.
   - Without it, the spec says C is "taken to keep what it is handed". Whether that blocks passing a local is unclear.
8. **The type `len()` returns.**
   - I assumed `i64` and converted with `to_u32`/`to_u64`.
   - If it is something else, the conversions are refused.
9. **`compressBound` parameter as `u32` versus `u64`.**
   - I used `u32`, as the spec says.
   - `u64` builds on Linux and macOS and is refused on Windows.
10. **Error codes for `each_block`'s return value.**
    - I ignored it, since the header doesn't say what it means.
    - Any failure inside `each_block` goes unnoticed.
11. **Whether either library calls the platform layer (which would require `layer`).**
    - I assumed neither does.
    - The spec says only that the group "must say `layer`". If one did, nothing here says how a missing `layer` would show up.
12. **Package manifest, version, publish command and `sum`.**
    - I wrote none, because the spec defines none.
    - Any manifest I invented could go unnoticed or be refused; I can't tell which.
13. **Whether `check` and `test` accept a module with no `main`.**
    - I assumed yes.
    - If not, the tools refuse.
14. **Testing on all three platforms.**
    - I chose to. The spec implies it but never says it.
    - Skipping it lets the width mistakes in points 1, 3 and 9 go unnoticed.

## argument

On types, the spec is decisive and unusually helpful. It says plainly that an `unsigned long` out-parameter or callback parameter needs "a header of your own", and that `unsigned long` is `u32`/`u64`. That sentence alone drives the right design. But it says nothing about how a package's own C header is located, compiled or shipped. It defines no publish command, no manifest and no version field, and doesn't say whether `check`/`test` take a module without `main`. It also leaves the length type of `len()` and const array lends unstated. Half of item 2 therefore rests on "none says it". And the worst type mistakes are refused only when built on Windows, so a model testing on one system ships them unnoticed. Left to guess, not misled: object.

## prediction

Among models given these same files:
- At least 70% will name `heroes doc` and `heroes test` before publishing, and will say no sentence describes publishing.
- Fewer than 40% will route the `uLongf *` out-parameters through a header of their own; most will bind `@destLen: u64` directly.
- Fewer than 30% will both count blocks correctly (count in C, or say a Heroes callback can't keep state) and avoid typing the callback's `size` as `u64`.
- Fewer than 15% will match all four of my answers in substance.

## condition

- **Towards approve:** most models (60% or more) independently produce a shim header for the out-parameters and the callback, and the tools accept a static-inline package header found next to the module. That would show the spec decides the hard part.
- **Towards veto:** most models confidently bind `@destLen: u64` and a `size: u64` callback, reading "`u64` where it says `size_t`" as covering `unsigned long`, and the error surfaces only on Windows.

## context

Only `brief.md`, `task.md` and `spec.md` from this directory reached my context, plus the harness's general system prompt (agent identity, working directory, date and tool-use instructions). No other project instruction, rule, contract, memory or document did.