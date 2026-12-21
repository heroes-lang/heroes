I could only read files, so `report.md` was not written. Per the brief, the whole report follows here.

# report.md

## answer

**1. `zmini.hero`**

```
## The binding

# zlib's one-shot compression, read from zlib.h and linked from libz.
extern "zlib.h" link "z"
    constant Z_OK: i32
    constant Z_MEM_ERROR: i32
    constant Z_BUF_ERROR: i32
    function compressBound(source_len: u64) -> u64
    function compress2(@dest: [u8] counted_by dest_len lent,
        @dest_len: u64 lent,
        source: [u8] counted_by source_len lent,
        source_len: u64,
        level: i32) -> i32

## What programs call

# The largest number of bytes `compress_bytes` can produce from `n` bytes.
#
# - `n`: the length of the input in bytes, 0 or more.
function max_compressed_len(n: i64) -> i64?
    c_n = to_u64(n)?
    return to_i64(compressBound(c_n))

# Compresses `data` into the zlib format at `level`.
#
# - `data`: the bytes to compress.
# - `level`: 0 (store only) to 9 (smallest), or -1 for zlib's default.
function compress_bytes(data: [u8], level: i32) -> [u8]?
    if level < -1 || level > 9
        return fail(code: "bad_level", msg: f"level {level} is not between -1 and 9")
    source_len = to_u64(data.len())?
    cap = compressBound(source_len)
    out: [u8] @= []
    out_len @= cap
    rc = compress2(dest: @out, dest_len: @out_len, source: data, source_len: source_len, level: level)
    if rc == Z_MEM_ERROR
        return fail(code: "out_of_memory", msg: "zlib could not allocate its state")
    if rc == Z_BUF_ERROR
        return fail(code: "buffer_too_small", msg: "compressBound's size did not hold the output")
    if rc != Z_OK
        return fail(code: "zlib_failed", msg: f"compress2 answered {rc}")
    n = to_i64(out_len)?
    return ok(out.slice(from: 0, to: n))

# The default level writes zlib's header, 0x78 0x9c.
test "compress_bytes: the default level starts with zlib's header"
    packed = compress_bytes([104, 101, 108, 108, 111], -1).must()
    assert packed[0] == 0x78
    assert packed[1] == 0x9c
    assert packed.len() <= max_compressed_len(5).must()

# Empty input still gives a whole stream: header, empty final block, adler32.
test "compress_bytes: empty input at level 9 is eight bytes"
    packed = compress_bytes([], 9).must()
    assert packed.len() == 8
    assert packed[1] == 0xda

test "compress_bytes: a level above 9 fails bad_level"
    match compress_bytes([1, 2, 3], 10)
        .ok _ => assert false
        .err e => assert e.code == "bad_level"

test "max_compressed_len: a negative length fails does_not_fit"
    match max_compressed_len(-1)
        .ok _ => assert false
        .err e => assert e.code == "does_not_fit"
```

The package uses no other package, so it has no `heroes.toml` ("a program that uses no package has no catalogue"). I would add no other file.

**2. Commands before publishing 1.0.0, in order**

1. `heroes test zmini.hero`. This compiles the module, including the `extern` group. During that compile, clang checks result types and constants against `zlib.h`, and parameter widths and signs are refused if they disagree. It links `-lz` and runs the four tests: header bytes, the empty stream, the bad level and the bad length. A run where every test was skipped would fail.
2. `heroes doc zmini.hero`. This prints the declarations, their documentation and their examples. It refuses a doc comment whose `- \`name\`:` lines do not name each parameter once, in order.
3. Run `heroes test zmini.hero` again on each platform I claim to support, especially one where `long` is 32 bits (Windows). The widths of `uLong` and `uLongf` depend on the platform, and the check only runs against the header on the machine doing the build.
4. Publish. The specification names no publish command, no package manifest and no way to declare the version 1.0.0. It also names no build or check command apart from `test`, `doc` and `add`. I would not invent one. That step is outside the text.

**3. A wrong width, `compressBound` declared `-> i32`**

It is refused at command 1, `heroes test`, because that compiles the group. So it is refused before publishing, as long as I run that command. I rest this on: "clang checks every result type, constant and record field against that header, and a result may be wider than C's." `i32` is narrower than `uLong` and has the wrong sign, so it is not covered by the "wider" allowance.

Two gaps:
- The text never says outright that a narrower result is refused, only that it is "checked" and that a wider one is allowed. I read "checks" as "refuses on disagreement".
- The check runs only against the header of the platform doing the build. My own `u64` parameters would therefore pass on Linux and macOS but be refused on Windows (where `uLong` is 32 bits, and u64 → u32 is not an exact conversion). That refusal would only appear when a Windows user builds, after publication, unless I run step 3.

If the wrong width were on a parameter instead, the sentence would be: "A parameter and a field are declared at the header's own width and sign … and one that disagrees is refused."

## verdict

**object**

## choice_points

1. **Width of `uLong` / `uLongf *`.** I chose `u64` (correct for LP64). With `u32`, Windows works and Linux/macOS are refused. A wrong choice is refused by the tools, but only on the platform it is wrong for. The spec has no per-platform declaration, so no single file is right everywhere.
2. **Result type of `compress2`.** I chose `i32`, matching C. `-> i64` is also legal ("a result may be wider"); then the constants would need to be `i64`, as in the sqlite example. Either works; mixing them is refused by the type checker ("no implicit conversions").
3. **Destination buffer.** I chose `@dest: [u8] counted_by dest_len lent`. The alternative is `ptr`, which has no way to lend a `[u8]`. A wrong mark here is probably refused, but the text does not say.
4. **`counted_by` naming an `@` sibling whose value C overwrites.** The spec does not say whether the array is left at the length before the call or after it. I made the code safe either way by slicing to `out_len` after the call. If a model trusts the array's length instead and the length kept is the one before the call, the output is padded with zeros and nothing notices.
5. **Const source buffer (`const Bytef *`).** I chose `source: [u8] counted_by source_len lent`, without `@`. The spec describes only arrays C writes, plus "a record … lent without @ is a pointer to const". The other choices are `@source` (needs a mutable cell, and C would be allowed to write) or `cstr` via `.cstr()` (aborts at run time on any zero byte in binary data). The `cstr` mistake would go unnoticed until data containing a zero arrives.
6. **`lent` on `@dest_len`.** I added it, because "a parameter, @ or not, is taken to keep what it is handed unless declared lent". Without it, C is taken to keep a place that is a local. The spec does not say whether that is refused.
7. **Named arguments to `compress2`.** I named every argument, because two `u64` and two `[u8]` parameters share a type. Leaving them positional is refused by the compiler.
8. **Names of the wrappers.** I chose `compress_bytes` and `max_compressed_len`, not `compress` or `bound`, because `zlib.h` itself declares `compress` and the spec does not say how program names meet C names. If that is a clash, it is unknown whether it would be refused or go unnoticed.
9. **Binding `Z_*` constants.** I added three constants beyond the two functions the task names. Hard-coding `0` would also work, and a wrong value there would go unnoticed.
10. **Exposing the raw binding.** I kept it in the one module, so users can call `zmini.compress2` directly. The `internal/` path would hide it, but the task fixes one module. Nothing refuses either choice.
11. **Test byte values.** I hard-coded zlib's header bytes and the 8-byte empty stream from my own knowledge of zlib, not from the spec. If I were wrong, the tests would catch it.
12. **The command list.** The spec names only `heroes test`, `heroes doc` and `heroes add`. The arguments, the build step, the publish step and the manifest are my own guesses, and nothing checks them.

## argument

The specification settles the core binding: out-parameters as `@` single elements, `size_t`-style widths, named arguments for shared types, and clang checking results. It also settles item 3 by a sentence I can quote. But it leaves the important parts of this task to guessing. `uLong`'s width depends on the platform, and there is no per-platform declaration, so a package correct on Linux is refused on Windows only after publication. A const input array has no stated form. A `counted_by` sibling that C rewrites has no stated length afterwards. No publish, build or version mechanism exists in the text. A model will write a plausible file, but it does so by inference, not because the text decided.

## prediction

For models given these three files:
- **compressBound:** at least 80% declare it `u64 -> u64`.
- **Destination buffer:** at least 70% write `@dest: [u8] counted_by dest_len` and `@dest_len: u64`.
- **Source buffer:** at most 50% choose the same form I did (`[u8] counted_by … lent` without `@`).
- **Windows / `uLong`:** at most 25% raise the platform width of `uLong`.
- **Item 3:** at least 70% say it is refused at compile/`heroes test` before publishing, citing the "clang checks every result type" sentence.
- **Publish step:** at most 30% say no publish command exists in the spec; the rest invent one, such as `heroes publish` or `heroes build`.

## condition

I would move to **approve** if runs showed at least 80% of models agreeing on the source-parameter form and the publish procedure, and if the toolchain's `heroes test` checks against headers for every target, not just the host.

I would move to **veto** if the source form most models write (for example `cstr` via `.cstr()`) compiles and aborts on zero bytes, or if a narrower result type turns out to be accepted.

## context

Only `brief.md`, `spec.md` and `task.md` from this directory, plus the system and agent instructions of this session. I also used my own background knowledge of zlib (`uLong` widths, return codes, header bytes, the empty-stream layout), which is not in the files. I read no other file and no memory or project document.