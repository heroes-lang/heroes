# Report on the `zmini` task: binding zlib and a callback library from the Heroes specification

## answer

**1. Package files**

The package is three files at its root: `zmini.hero` and two C headers of my own. It has no `heroes.toml`, because it uses no package. The spec says nothing of any file that would name the package or its version, so I wrote none.

The spec says: "a field, an out-parameter, an array, or a callback's parameter or result of either [`long`/`unsigned long`] has no one width, and a header of your own converts it." Both groups hit that rule. In `compress2` and `uncompress`, the `uLongf *` is an out-parameter. In `each_block`, the callback's `unsigned long size` is a callback parameter. So each group is written over a header of my own that includes the C header, still linking `z` and `blocks`. Only `compressBound` is bound directly.

`zmini_zlib.h`:
```c
#ifndef ZMINI_ZLIB_H
#define ZMINI_ZLIB_H
#include <limits.h>
#include <stdint.h>
#include <zlib.h>

/* uLongf * has no one width (32 bits on Windows, 64 elsewhere): fixed widths here. */
static inline int zmini_compress2(unsigned char *dest, uint64_t dest_cap, uint64_t *dest_len,
                                  const unsigned char *src, uint32_t src_len, int level) {
    uLongf n = dest_cap > (uint64_t)ULONG_MAX ? (uLongf)ULONG_MAX : (uLongf)dest_cap;
    int rc = compress2(dest, &n, src, (uLong)src_len, level);
    *dest_len = (uint64_t)n;
    return rc;
}

static inline int zmini_uncompress(unsigned char *dest, uint64_t dest_cap, uint64_t *dest_len,
                                   const unsigned char *src, uint32_t src_len) {
    uLongf n = dest_cap > (uint64_t)ULONG_MAX ? (uLongf)ULONG_MAX : (uLongf)dest_cap;
    int rc = uncompress(dest, &n, src, (uLong)src_len);
    *dest_len = (uint64_t)n;
    return rc;
}
#endif
```

`zmini_blocks.h`:
```c
#ifndef ZMINI_BLOCKS_H
#define ZMINI_BLOCKS_H
#include <stdint.h>
#include <blocks.h>

typedef struct zmini_tally { uint64_t n; } zmini_tally;

/* The callback as the program sees it: size at a fixed width. */
typedef int (*zmini_block_fn)(uint8_t *block, uint64_t size, void *ctx);

struct zmini_each_ctx { zmini_block_fn f; void *ctx; };

static int zmini_each_trampoline(unsigned char *block, unsigned long size, void *ctx) {
    struct zmini_each_ctx *c = (struct zmini_each_ctx *)ctx;
    return c->f((uint8_t *)block, (uint64_t)size, c->ctx);
}

static inline int zmini_each_block(zmini_block_fn f, zmini_tally *tally) {
    struct zmini_each_ctx c = { f, tally };
    return each_block(zmini_each_trampoline, &c);
}

static inline void zmini_tally_bump(void *ctx) { ((zmini_tally *)ctx)->n += 1; }
#endif
```

`zmini.hero`:
```
## zlib compression and the blocks library

extern "zmini_zlib.h" link "z"
    constant Z_OK: i32
    constant Z_DEFAULT_COMPRESSION: i32
    function compressBound(source_len: u32) -> u64
    function zmini_compress2(@dest: [u8] counted_by dest_cap lent, dest_cap: u64,
        @dest_len: u64 lent, src: [u8] counted_by src_len lent, src_len: u32,
        level: i32) -> i32
    function zmini_uncompress(@dest: [u8] counted_by dest_cap lent, dest_cap: u64,
        @dest_len: u64 lent, src: [u8] counted_by src_len lent,
        src_len: u32) -> i32

extern "zmini_blocks.h" link "blocks"
    record Block tag uint8_t
    record Tally tag zmini_tally
        n: u64
    function zmini_each_block(f: (function(Block, u64, ptr) -> i32), @tally: Tally lent) -> i32
    function zmini_tally_bump(ctx: ptr)

# Compresses `data` with zlib at `level`.
#
# - `data`: the bytes to compress, fewer than 2^32 of them.
# - `level`: 0 to 9, or `Z_DEFAULT_COMPRESSION`.
function compress(data: [u8], level: i32) -> [u8]?
    n = to_u32(data.len())?
    cap = compressBound(n)
    out: [u8] @= []
    got: u64 @= 0
    rc = zmini_compress2(dest: @out, dest_cap: cap, dest_len: @got, src: data, src_len: n, level: level)
    if rc != Z_OK
        return fail(code: "zlib_error", msg: f"compress2 returned {rc}")
    return ok(out.slice(from: 0, to: to_i64(got)?))

# Decompresses `data`, which zlib wrote from at most `size` bytes.
#
# - `data`: the compressed bytes, fewer than 2^32 of them.
# - `size`: the size of the original bytes, or more.
function decompress(data: [u8], size: u64) -> [u8]?
    n = to_u32(data.len())?
    out: [u8] @= []
    got: u64 @= 0
    rc = zmini_uncompress(dest: @out, dest_cap: size, dest_len: @got, src: data, src_len: n)
    if rc != Z_OK
        return fail(code: "zlib_error", msg: f"uncompress returned {rc}")
    return ok(out.slice(from: 0, to: to_i64(got)?))

function count_one(_: Block, _: u64, ctx: ptr) -> i32
    zmini_tally_bump(ctx)
    return 0

# Answers how many blocks the library holds.
function count_blocks() -> u64
    t @= Tally(n: 0)
    _ = zmini_each_block(count_one, @t)
    return t.n

test "compress: a round trip gives the bytes back"
    data: [u8] = [104, 101, 108, 108, 111]
    packed = compress(data: data, level: Z_DEFAULT_COMPRESSION).must()
    assert decompress(data: packed, size: 5).must() == data

test "count_blocks: two walks agree"
    assert count_blocks() == count_blocks()
```

**How the callback keeps its count.** Heroes has no closures and no mutable globals, so the callback cannot capture state. The count therefore lives in a struct of the group, `Tally`. It is lent to C with `@`, reaches the callback as `ctx: ptr`, and is increased by a C helper. The spec says "C writes back through the lend only where the binding is a `@` name", and `t` is one.

**2. Commands before publishing 1.0.0, in order**

1. **`heroes check zmini.hero`** checks syntax and types quickly. No sentence says what it checks. The spec only says that clang checks extern types "at `heroes build`, `run` and `test`, never at `heroes check`." So it does **not** check the extern types.
2. **`heroes doc zmini.hero`** checks the doc comments. The spec says it "refuses a comment whose lines do not name each parameter once, in order."
3. **`heroes test zmini.hero`**, run on macOS, Linux and Windows, does two things:
   - It runs the tests. The spec says: "`test` blocks run only when asked for".
   - It is the only command that checks the extern types against the headers without a `main`. The spec says: "At `heroes build`, `run` and `test`, never at `heroes check`, clang checks every result type, constant and record field against that header", and a parameter "that disagrees is refused".

   It must run on each platform because `unsigned long` changes width. No sentence says to test on each platform. I also cannot use `heroes build` here, because the spec says "the file you compile holds `function main()`" and a package module has none.
4. **The publish command itself.** No sentence names one, nor how version 1.0.0, the package name or the `sum` is recorded. The spec only says the catalogue records an "exact version and `sum`".

**3. `count.hero` and the commands to run it**

```
use <zmini>/zmini

function main()
    print(zmini.count_blocks())
```

1. **`heroes add zmini`** writes the `[dependencies.zmini]` entry, with version and `sum`, into a new `heroes.toml` beside `count.hero`. The spec says: "`heroes add json` writes that entry". No sentence says how 1.0.0 is chosen or whether it fetches the package.
2. **Install zlib and `libblocks` with their headers.** No sentence says how; this is outside the tools.
3. **`heroes run count.hero`** builds, checks the headers, links `z` and `blocks`, runs the program and prints the count. The spec says: "`heroes run f.hero` builds and runs it." The alternative is `heroes build count.hero` and then running the binary it writes, on the same sentence.

**4. Why each type**

- **`compressBound(source_len: u32) -> u64`**: the spec says "`unsigned long` is `u32` and `u64`", meaning `u32` as a parameter and `u64` as a result, "to build on every platform".
- **`Z_OK`, `Z_DEFAULT_COMPRESSION: i32`**: these are C `int` macros, and "a result or a constant may be any integer type that holds every value".
- **`zmini_compress2` / `zmini_uncompress`**: an out-parameter of `uLongf` "has no one width", so they go through my header, which uses fixed widths.
  - `@dest: [u8] counted_by dest_cap lent`: C writes several `unsigned char`, so this is a `[u8]` with a count. The spec says such an array is handed to C as `N` elements and left as exactly those `N`. It is `lent` because C does not keep it.
  - `dest_cap: u64`: this is a `uint64_t`. Separating the capacity from the out-length gives `counted_by` a plain sibling to name.
  - `@dest_len: u64 lent`: an out-parameter is an `@` parameter whose target is one element at the header's width; `lent` because C does not keep it.
  - `src: [u8] counted_by src_len lent`, without `@`: the source is `const`, so C only reads it.
  - `src_len: u32`: zlib's `uLong` is 32 bits on Windows.
  - `level: i32`: C `int`.
  - Result `i32`: C `int`.
- **`Block tag uint8_t`**: a callback's pointer parameter must be "a `cstr` or a handle", and "`tag uint8_t` is `unsigned char *`". Using a handle rather than `ptr` also keeps the callback's parameters at distinct types. That avoids mandatory names, which would make `block` an unused, compile-refused parameter.
- **Callback `(function(Block, u64, ptr) -> i32)`**: the size is `uint64_t` via my header, `ptr` is `void *` ("`ptr` being `void *` alone there"), and the result is C `int`.
- **`@tally: Tally lent`**: a pointer to a group struct whose field C writes, valid only for the call.
- **`Tally.n: u64`**: a field at the header's width, `uint64_t`.
- **`zmini_tally_bump(ctx: ptr)`**: it takes `void *`, and it has no `->` because "`()` is `void`".

## verdict

object

## choice_points

- **`uLongf *` bound directly vs. through my header.** I wrapped it. Binding `@dest_len: u64` directly against `uLongf *` builds on Linux. It is refused on macOS, where `uint64_t` is `unsigned long long`, and on Windows, where it is 32-bit. The tools catch this only on those platforms, and only at build or test, never at `check`.
- **Callback `size` as `u64` directly vs. through my header.** I wrapped it. The same rule applies; a direct `u64` would be wrong on Windows. Whether clang refuses a function-pointer mismatch or it passes silently is unstated.
- **The task says "group over `zlib.h`" but the spec forces a header of my own.** I wrote my own header that includes `zlib.h`. Keeping `zlib.h` as the group's header cannot bind `compress2` portably.
- **How my header's code is compiled.** I used `static inline` bodies in the header. The spec never says a header may hold bodies or how they compile. If it can't, the build fails with link errors, which are refused, not silent.
- **Where `"zmini_zlib.h"` is searched for** when a program compiles a package. The spec doesn't say. A wrong guess is refused at build.
- **`counted_by` on a non-`@` array (`src`).** The spec only shows it with `@`. The alternative, `@src`, would force a mutable copy and could resize the source. Refused or not: unknown.
- **The type of `len()`.** I assumed `i64`, hence `to_u32` and `to_i64`. If it is `u64`, those calls are refused as type errors, so a wrong guess is caught.
- **Callback state.** I used a C-held tally through `ctx`. The alternative, counting entirely in C, would bind `each_block` with no callback. Either works, and the spec offers no Heroes-side way to capture state.
- **`Block` handle vs. `ptr` in the callback.** I used a handle. With `ptr` the callback has two `ptr` parameters; names become mandatory and an unused `block` is a compile error, so that choice is refused.
- **Version, manifest and publish command.** None exists in the spec. I wrote none, and nothing would catch their absence.
- **`link "z"` on Windows**, where the library is often `zlib`. I kept `z`. A wrong choice is refused at link on that platform only.

## argument

The spec settles every width question clearly: `u32` as parameter, `u64` as result, and an explicit statement that out-parameters and callback parameters of `long` have no portable width. Model and tools stay in agreement on these. Then it stops. It says "a header of your own converts it" without saying how that header is found or compiled inside a package. It also gives no way for a callback to keep state. Publishing is not described at all: no publish command, no manifest, no place for the version. On item 2, a model must invent half its commands or admit there are none. And `heroes check`, the natural pre-publish command, explicitly skips the extern checks, which matter most here. The reader is left to guess, not misled.

## prediction

Of models given these files:
- at least 80% bind `compressBound` as `u32 -> u64`;
- at most 40% add a header of their own for both the `uLongf *` and the callback's `unsigned long`;
- at most 30% state that no publish command exists, rather than inventing `heroes publish`;
- at most 50% name `heroes test`, not `check`, as the step that checks extern types.

## condition

I would move to **approve** if at least 70% of models, on first try, wrapped both width-ambiguous sites and reported publishing as unspecified, rather than inventing it. I would move to **veto** if most models bind `uLongf *` directly as `@: u64` and believe it portable after a Linux-only test passes.

## context

Only `brief.md`, `spec.md` and `task.md` from this directory reached my context, plus the system framing that I am a Claude agent with file-reading tools. No other instruction, memory or document did.