I had no write tool in this session, only Read, so I couldn't create `report.md`. As the brief allows, the whole report is below.

# report.md

## answer

**1. `zmini.hero`, written whole**

```
## zmini: zlib's one-shot compression

extern "zlib.h" link "z"
    constant Z_OK: i32
    constant Z_MEM_ERROR: i32
    constant Z_STREAM_ERROR: i32
    constant Z_DEFAULT_COMPRESSION: i32
    function compressBound(source_len: u64) -> u64
    function compress2(@dest: [u8] counted_by dest_len lent,
        @dest_len: u64 lent,
        source: [u8] counted_by source_len lent,
        source_len: u64,
        level: i32) -> i32

# The most bytes `compress` can produce from `n` bytes.
#
# - `n`: how many bytes are to be compressed.
function max_compressed_len(n: u64) -> u64
    return compressBound(n)

# Compresses `data` into one zlib stream at the given level.
#
# - `data`: the bytes to compress.
# - `level`: 0 to 9, or Z_DEFAULT_COMPRESSION.
function compress(data: [u8], level: i32) -> [u8]?
    source_len = to_u64(data.len())?
    out: [u8] @= []
    out_len @= compressBound(source_len)
    code = compress2(dest: @out, dest_len: @out_len, source: data,
        source_len: source_len, level: level)
    if code == Z_MEM_ERROR
        return fail(code: "out_of_memory", msg: "zlib could not allocate")
    if code == Z_STREAM_ERROR
        return fail(code: "bad_level", msg: f"level {level} is not 0 to 9 or -1")
    if code != Z_OK
        return fail(code: "zlib_error", msg: f"compress2 answered {code}")
    n = to_i64(out_len)?
    return ok(out.slice(from: 0, to: n))

# Compresses `data` at zlib's default level.
#
# - `data`: the bytes to compress.
function compress_default(data: [u8]) -> [u8]?
    return compress(data, Z_DEFAULT_COMPRESSION)

# A repetitive input shrinks and comes out as a valid zlib header.
test "compress: 1000 repetitive bytes shrink behind a zlib header"
    data: [u8] @= []
    for i in range(from: 0, to: 1000)
        data @ data.push(to_u8(97 + i % 4).must())
    out = compress(data, 6).must()
    assert out.len() < data.len()
    assert out[0] == 0x78
    assert out[1] == 0x9c
    header = to_u16(out[0]).must() * 256 + to_u16(out[1]).must()
    assert header % 31 == 0

test "compress: a level out of range fails bad_level"
    data: [u8] = [1, 2, 3]
    code = match compress(data, 12)
        .ok _ => "none"
        .err e => e.code
    assert code == "bad_level"

test "max_compressed_len: never below the input"
    assert max_compressed_len(1000) >= 1000
```

I would not write a `heroes.toml`. The package uses no other package, and the spec says such a program "has no catalogue". The spec never says how a package states its own name or version, so I wrote no file for that either.

**2. Commands before publishing 1.0.0, in order**

1. `heroes test zmini.hero` compiles the module with its tests, so clang checks the `extern` group against `zlib.h` (result types, constants and parameter widths) and links `-lz`. It then runs the three tests. The spec calls the tool `heroes test` but never shows its arguments, so the file argument is my guess.
2. `heroes doc zmini.hero` prints the declarations, their documentation and the examples. It refuses a doc comment that does not name each parameter once, in order.
3. Building with no tests, and publishing itself: the spec names no command for either. It names only `heroes add`, `heroes doc` and `heroes test`. Anything like `heroes build` or `heroes publish` would be my invention, so I list neither. It also doesn't say how a module with no `main` gets compiled outside `heroes test`. That is one reason I wrote tests: they make sure the extern group really is compiled before publishing.

**3. `compressBound` declared `-> i32`**

This is refused at command 1, `heroes test`, which compiles the group, so it is refused before publishing. The answer rests on this sentence: "clang checks every result type, constant and record field against that header, and a result may be wider than C's." `i32` is narrower than `uLong` and has the wrong sign. The spec doesn't say which command runs that check; I infer it from "clang checks" happening whenever the module is compiled. If the package had no tests and I ran only `heroes doc`, nothing in the spec says the check would run at all.

## verdict

**object**

## choice_points

1. **How wide `uLong` / `uLongf` is.** I chose `u64` (the size on Linux and macOS).
   - The spec gives no way to declare a width per platform. On Windows `unsigned long` is 32 bits. There, `source_len: u64` and `@dest_len: u64` would be refused, because they disagree with the header and a pointed-at element has to match exactly.
   - `source_len: u32` would pass everywhere ("a parameter C converts exactly"), but nothing like that works for `dest_len`.
   - **Refused or unnoticed:** refused by the tools, but only on the platform where the build runs. A build on Linux alone would not notice that Windows breaks.
2. **The `compressBound` result.** I chose `u64`. Anything at least as wide is allowed ("a result may be wider"). `i32` or `u32` would be refused on 64-bit builds.
3. **The destination buffer.** I chose `@dest: [u8] counted_by dest_len lent`. A `ptr` would also be accepted ("what a ptr points at" is exempt), but then no bounds would be checked and C could overrun the buffer unnoticed.
4. **`counted_by` naming an `@` sibling.** The spec doesn't say whether "leaves the array exactly those N" means N before the call or after C rewrote it. I take the slice to `out_len` either way, so both readings give the same answer. If I left the slice out, one reading would leave trailing zeros up to the bound, and nothing would notice.
5. **The source buffer: `source: [u8] counted_by source_len lent`, without `@`.** The spec says "pointer to const" only for records. I extended it to arrays by analogy. Leaving out `lent` would make C "keep" the bytes; whether the tools refuse that, I can't tell from the spec.
6. **`lent` on `@dest_len`.** I added it because zlib doesn't keep the pointer. Without it, the binding would wrongly say that C keeps the place. That would probably go unnoticed.
7. **Width of the constants and the `compress2` result.** I chose `i32`, matching C's `int`. `i64` would also pass, and that is what the spec's sqlite example uses.
8. **What `len()` returns.** I assumed `i64`; the spec never says. If it is wrong, the compiler refuses it.
9. **Commands and publishing.** These are covered in answer 2. A wrong guess at a command name would fail visibly. Leaving out compilation entirely would go unnoticed.
10. **Writing tests at all.** With no test, nothing in the spec makes sure the extern group is checked before publishing.

## argument

For item 3, the spec decided: one sentence says result types are checked and may only be wider, so `-> i32` is refused. Everything else was left to me:

- **Commands:** no build or publish command is named, and nothing says how a package without `main` is compiled or how it declares 1.0.0.
- **Platform width:** `uLong` differs by platform and the per-width rule gives no portable declaration for `uLongf *`, so a build that passes on Linux still breaks on Windows.
- **`counted_by` on an `@` sibling:** the post-call length is ambiguous.

None of this misleads; it leaves a model to guess. A model trusting only the commands the spec names could publish with the extern group never compiled. Hence object, not veto.

## prediction

Among models given these same files:

- At least 75% declare `compressBound(... u64) -> u64` and `compress2 ... -> i32`.
- At least 70% answer that `-> i32` is refused at compile or test time, citing the "clang checks every result type" sentence.
- At most 35% give a command list without an invented command (`heroes build` / `heroes publish` / `heroes check`).
- At most 20% mention that `uLong` is 32 bits on Windows.

## condition

- **Towards approve:** at least 80% of fresh models produce the same bindings and the same command list with no invented commands, and their packages build on both LP64 and LLP64 platforms.
- **Towards veto:** most models confidently publish without any command that compiles the extern group, or claim `-> i32` is accepted, because they read "may be wider" as allowing narrower too.

## context

Besides `brief.md`, `spec.md` and `task.md`, my context held the agent-harness system prompt (Claude Agent SDK, working-directory path, date, tool-use instructions). No other instruction, rule, contract, memory or document reached it.