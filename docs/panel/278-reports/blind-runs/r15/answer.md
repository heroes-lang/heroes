# Report on `zmini`: does the Heroes spec lead a model to a correct first try?

## answer

**1. `zmini.hero`.** No other file is needed. The spec defines no package manifest, and this package uses no packages, so it has no catalogue.

```
# zmini: compression with zlib, and a count of the blocks the blocks library holds.

extern "zlib.h" link "z"
    constant Z_OK: i64
    function compressBound(source_len: u64) -> u64
    function compress2(@dest: [u8] counted_by dest_len lent, @dest_len: u64 lent,
        source: [u8] counted_by source_len lent, source_len: u64, level: i32) -> i64
    function uncompress(@dest: [u8] counted_by dest_len lent, @dest_len: u64 lent,
        source: [u8] counted_by source_len lent, source_len: u64) -> i64

extern "blocks.h" link "blocks"
    function each_block(f: (function(block: ptr, size: u64, ctx: ptr) -> i32), ctx: ptr) -> i64

# The file, in the working directory, that the block count is kept in while it is taken.
constant COUNTER_PATH: str
    ".zmini-block-count"

# Compresses bytes with zlib.
#
# - `data`: the bytes to compress.
# - `level`: zlib's level, 0 to 9, or -1 for zlib's default.
function pack(data: [u8], level: i32) -> [u8]?
    n = to_u64(data.len())?
    out: [u8] @= []
    out_len @= compressBound(n)
    rc = compress2(dest: @out, dest_len: @out_len, source: data, source_len: n, level: level)
    if rc != Z_OK
        return fail(code: "zlib_failed", msg: f"compress2 answered {rc}")
    return ok(out.slice(from: 0, to: to_i64(out_len)?))

# Decompresses bytes that pack produced.
#
# - `data`: the compressed bytes.
# - `size`: the length of the original bytes.
function unpack(data: [u8], size: u64) -> [u8]?
    n = to_u64(data.len())?
    out: [u8] @= []
    out_len @= size
    rc = uncompress(dest: @out, dest_len: @out_len, source: data, source_len: n)
    if rc != Z_OK
        return fail(code: "zlib_failed", msg: f"uncompress answered {rc}")
    return ok(out.slice(from: 0, to: to_i64(out_len)?))

function tally(block: ptr, size: u64, ctx: ptr) -> i32
    _ = block
    _ = size
    _ = ctx
    match read_file(path: COUNTER_PATH)
        .ok text =>
            match write_file(path: COUNTER_PATH, text: text + "x")
                .ok _ => return 0
                .err _ => return 1
        .err _ => return 1

# Answers how many blocks the blocks library holds.
function block_count() -> i64?
    write_file(path: COUNTER_PATH, text: "")?
    _ = each_block(f: tally, ctx: nullptr)
    seen = read_file(path: COUNTER_PATH)?
    write_file(path: COUNTER_PATH, text: "")?
    return ok(seen.len())

# pack: what unpack gives back is what was packed.
test "pack: round trip"
    data: [u8] = [104, 101, 108, 108, 111, 104, 101, 108, 108, 111]
    packed = pack(data: data, level: 6).must()
    assert unpack(data: packed, size: 10).must() == data
```

How the block count works: the spec gives a callback no way to keep state between calls. It has no closures, no mutable globals, no way to read through a `ptr`, and a mailbox may not appear in an `extern` signature. So `tally` adds one byte to a file for each block, and the count is that file's length. This is my workaround; the spec does not offer it. It is not safe if two counts run at once. It also needs a working directory it can write to, and it leaves a file behind, because the spec has no built-in to delete one.

**2. Commands before publishing 1.0.0**, in order:

1. **`heroes doc zmini.hero`** checks that each doc comment names its parameters once and in order. It rests on: "`heroes doc` prints a module's declarations, what documents them and their examples, and refuses a comment whose lines do not name each parameter once, in order." No sentence gives the argument form.
2. **`heroes test`, run on macOS, Linux and Windows**, runs the round-trip test. Building it also makes clang check the `extern` groups against `zlib.h` and `blocks.h` on each platform. It rests on "`test` blocks run only when asked for" and "clang checks every result type, constant and record field against that header", plus "one that disagrees is refused" for parameters. I expect Windows to refuse `@dest_len: u64`, because `unsigned long` is 32 bits there. The spec offers no fix for that (see choice point 1). No sentence says that a test run compiles the extern groups, or that a module without `main` can be tested on its own.
3. **Build a throwaway `count.hero` against a local copy**, using a hand-written `heroes.toml` entry `[dependencies.zmini]` with `path = "../zmini"`. This checks the package the way a user sees it. It rests on: "or by a local `path` alone, which nothing verifies." No sentence names the build command.
4. **Publish.** No sentence names a publish command, an index, or where the version `1.0.0` is declared.

**3. `count.hero`:**

```
use <zmini>/zmini

function main()
    match zmini.block_count()
        .ok n => print(n)
        .err e =>
            print(f"cannot count blocks: {e.msg}")
            exit(code: 1)
```

Commands, in order:

1. **`heroes add zmini`** writes the `heroes.toml` entry: source, exact version and `sum`. It rests on: "`heroes add json` writes that entry."
2. **Compile `count.hero`.** No sentence names this command. The spec only says "the file you compile holds `function main()`".
3. **Run the binary it produces.** No sentence says how. libz and libblocks must be found at link time and at run time, and no sentence says how that happens either.

**4. Why each type in the `extern` declarations:**

- **Results**
  - `compress2` and `uncompress` return `int`. I declared `i64` because "a result may be wider than C's", and it lets the result compare with `Z_OK: i64` without a conversion.
  - `compressBound` returns `u64`. That is `uLong` on LP64 systems (macOS, Linux), and wider than Windows' 32 bits, which is allowed for a result.
  - `each_block` returns `i64`, also widened from `int`.
- **`source_len: u64`** matches `uLong` on LP64. On Windows, `u64` against a 32-bit `unsigned long` disagrees and would be refused.
- **`@dest_len: u64 lent`** is the `uLongf *` out-parameter. The rule "@n: u64 where it says size_t *" holds it to the same width and sign. It is `lent` because zlib does not keep the pointer.
- **`@dest` and `source` are `[u8] counted_by … lent`.** `Bytef` is `unsigned char`, and `counted_by` allows arrays of numbers. `source` has no `@` because C only reads it (`const`). `dest` is `@` because C writes it.
- **`level: i32`** because C says `int`.
- **The callback:** `block: ptr` (`unsigned char *`; the callback is not handed an array), `size: u64` (`unsigned long`), `ctx: ptr` (`void *`), and an `i32` result (`int`). `block` and `ctx` share the type `ptr`, so the type has to name them.
- **`ctx: ptr`** on `each_block` is `void *`; I pass `nullptr`.
- **`Z_OK: i64`** follows the spec's own `SQLITE_OK` example.

## verdict

**object**

## choice_points

1. **Width of `unsigned long`.** I chose `u64`. `u32` would be refused on macOS and Linux; `u64` is refused on Windows. The tools refuse the wrong choice, but only when someone builds on that platform, so a package built only on macOS gets published broken for Windows. The spec has no per-platform type or conditional. For value parameters, `u32` might pass everywhere under "C converts exactly", but the out-parameter rule leaves no such way out.
2. **How wide a result is.** I chose `i64` for the `int` results. `i32` would also work, but then comparing with an `i64` constant is a type error, which the tools refuse.
3. **What `counted_by dest_len` reads, and when.** The spec does not say whether `N` is read before the call (the capacity) or after (the length written), or whether it may name an `@` sibling at all. I slice to `out_len` either way. Without the slice, a wrong reading would leave trailing zeros in the output, and that goes unnoticed.
4. **`source` without `@`.** I left it off, so the array is a read-only lend. The spec only describes `const` for records, so this is a guess. I don't know whether a wrong choice is refused.
5. **Callback parameters I don't use.** The spec makes me name a shared-type pair and also makes an unused parameter an error. I read each one with `_ = x`. Naming them `_` might be refused by the rule that the function must name the pair as its type does. Either way, the tools catch a wrong choice.
6. **How the callback keeps its count.** I used a file. The other options are a C shim, which the spec gives no way to build, or guessing what `each_block` returns. The file's flaws go unnoticed: two counts at once corrupt each other, and if reading the file fails, the callback stops early and the count comes back short without any error.
7. **What `each_block` returns.** I discarded it, because neither the task nor the spec says what it means. If I had guessed a meaning, a wrong guess would go unnoticed.
8. **Names of my functions.** I named them `pack` and `unpack` rather than `compress`, in case Heroes names clash with libz's C symbols. The spec says nothing about this. If there is a clash, the linker might refuse it, or the link might quietly bind the wrong symbol.
9. **Library name `"z"` on Windows.** I kept it, as the task says. It is often the wrong name there, and only the Windows link would show that.
10. **Commands for build, run and publish, and where the package's version lives.** The spec names none of them. I listed them as gaps rather than invent names.

## argument

The spec makes a parameter match the header's own width, but `uLong` is 64 bits on macOS and Linux and 32 bits on Windows. The spec gives no per-platform type or conditional, so the zlib out-parameter cannot be bound for all three platforms. The tools refuse the mistake only when someone builds on the losing platform, perhaps after publishing. Separately, a callback has no way to carry state: no closures, no globals, no reading through a `ptr`, and no mailbox in an `extern` signature. So "count the blocks" forces a workaround the spec never mentions. Finally, the spec names no build, run or publish command. On these points a model has to guess, so I object; the spec does not actively mislead, so this is not a veto.

## prediction

For models given these same files:

- At least 70% will declare `uLong` as `u64` and not mention Windows; at most 25% will flag the Windows width problem.
- At most 30% will produce a block count that would actually compile. Most will try a closure, a global or a `ptr` counter.
- At least 60% will invent a `heroes build`, `heroes run` or `heroes publish` command and not say that the spec does not name it.

## condition

I would change my verdict to approve if both of these happened:

- Most fresh models, given these files, flag the `unsigned long` platform split and find a block count that compiles.
- The real toolchain turns out to give a portable way to bind `unsigned long` (for example, accepting `u64` against a 32-bit `unsigned long *` on Windows) and to carry callback state through `ctx`.

I would change it to veto if the toolchain accepts a mismatched width for a pointed-to value without any error.

## context

Only `brief.md`, `spec.md` and `task.md` from this directory reached me, along with my standard system instructions as a Claude agent (a tool-use preamble). No other project rules, memory or documents were present.