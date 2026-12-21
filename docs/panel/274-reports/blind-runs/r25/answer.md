I couldn't create `report.md`: the only tool I have reads files and can't write them. As `brief.md` says to do in that case, the whole report follows.

# report.md

## answer

### 1. `zmini.hero`

```
# zlib's compression: one call that compresses an array of bytes into a zlib stream.

# The parts of zlib.h this package binds, linking libz.
extern "zlib.h" link "z"
    constant Z_OK: i32
    constant Z_STREAM_ERROR: i32
    constant Z_MEM_ERROR: i32
    constant Z_BUF_ERROR: i32
    function compressBound(source_len: u64) -> u64
    function compress2(@dest: [u8] counted_by dest_len lent,
        @dest_len: u64,
        source: [u8] counted_by source_len lent,
        source_len: u64,
        level: i32) -> i32

# Compresses `data` into a zlib stream at `level`, from 0 to 9, or -1 for zlib's default.
#
# - `data`: the bytes to compress.
# - `level`: 0 stores, 1 is fastest, 9 is smallest, -1 is zlib's default (6).
function compress(data: [u8], level: i32) -> [u8]?
    if level < -1 || level > 9
        return fail(code: "bad_level", msg: f"level {level} is not between -1 and 9")
    source_len = to_u64(data.len())?
    out: [u8] @= []
    out_len @= compressBound(source_len)
    status = compress2(dest: @out, dest_len: @out_len, source: data,
        source_len: source_len, level: level)
    if status == Z_OK
        n = to_i64(out_len)?
        return ok(out.slice(from: 0, to: n))
    if status == Z_MEM_ERROR
        return fail(code: "out_of_memory", msg: "zlib could not allocate its state")
    if status == Z_BUF_ERROR
        return fail(code: "buffer_too_small", msg: "the output did not fit compressBound's size")
    if status == Z_STREAM_ERROR
        return fail(code: "bad_level", msg: f"zlib refused level {level}")
    return fail(code: "zlib_error", msg: f"compress2 answered {status}")

# At the default level a zlib stream opens with the bytes 0x78 0x9c.
test "compress: a zlib stream at the default level"
    data: [u8] = [104, 101, 108, 108, 111]
    z = compress(data, -1).must()
    assert z[0] == 0x78
    assert z[1] == 0x9c

test "compress: empty input still gives a whole stream"
    data: [u8] = []
    z = compress(data, 9).must()
    assert z.len() > 2

test "compress: refuses a level outside -1 to 9"
    data: [u8] = [1, 2, 3]
    match compress(data, 10)
        .ok _ => assert false
        .err e => assert e.code == "bad_level"
```

Notes on the file:
- The output array starts empty. That relies on "hands C `N` elements, the array's own then zeros", where `N` here is `out_len`, set to compressBound's answer.
- After the call I trim the array to the length C wrote back.
- There's no `heroes.toml`, because the package uses no other package.

### 2. Commands before publishing 1.0.0, in order

1. **`heroes test zmini.hero`**
   - It compiles the module, so clang checks every `extern` result, constant and parameter against `zlib.h`, and the link against `-lz` is made.
   - It type-checks the Heroes code: unused bindings, the mandatory named arguments, exhaustiveness and so on.
   - It runs the three tests. A run where every test skipped fails.
   - The specification doesn't say that this command performs the clang check. I'm inferring it from "test blocks run only when asked for; ordinary builds ignore them", which implies a test run is a build.
2. **`heroes doc zmini.hero`**
   - It prints the declarations, their documentation and the examples. My first test is `compress`'s example, because it has a comment above it and its title opens with `compress:`.
   - It refuses a comment whose `- \`name\`:` lines don't name each parameter once, in order.
3. **A consumer smoke check.** I'd write a scratch program whose `heroes.toml` names `zmini` by a local `path`, with `use <zmini>/zmini` and a `main` that calls `zmini.compress`. Then I'd compile it.
   - This checks that the package is reachable as others will reach it.
   - The specification names no command that compiles a program. "`heroes build`" would be my guess, not the text's.
4. **Publish.** The specification names no publish command. It also doesn't say where the version `1.0.0` or the package name is recorded, or how the index computes `sum`. Whatever I wrote here would be invented.

### 3. A wrong width (`compressBound` declared `-> i32`)

- **Where it's refused:** at command 1 (`heroes test`), and at any compilation of the module, including every consumer's build. So yes, it's refused before I publish, provided I run that command on a machine that has `zlib.h`.
- **Why:** C's `uLong` is `unsigned long`, which is 64-bit unsigned on LP64 systems. `i32` is narrower and signed, so it isn't "wider than C's".
- **The sentence I rest it on:** "clang checks every result type, constant and record field against that header, and a result may be wider than C's."
- **What no sentence says:** which command runs that check. That it happens at `heroes test` is my inference.
- **The parameter case:** for a parameter declared `i32`, the sentence is "A **parameter** and a **field** are declared at the header's own width and sign … and one that disagrees is refused".
- **A caveat the text leaves open:** on Windows (LLP64), `uLong` is a 32-bit unsigned type.
  - There, my `source_len: u64` parameters disagree and would be refused.
  - My `-> i32` example is the same width as C's result but the wrong sign. Whether that counts as "wider" isn't said.
  - The check runs only on the platform where you build. Publishing from Linux or macOS would therefore not reveal a Windows refusal, which would surface later on a consumer's Windows build.

## verdict

**object**

## choice_points

1. **`compressBound` result type.**
   - I chose `u64`. `i64` might be accepted or refused on LP64, because "wider" is undefined for a sign change. `u32` or `i32` is refused by clang on LP64.
   - Caught by the tools on the platform you build on.
2. **Width of the `uLong` parameters.**
   - I chose `u64`, which is right on LP64. `u32` would be right on Windows and refused on LP64.
   - The specification has no per-platform declaration. Whichever platform the publisher doesn't build on goes unnoticed until a consumer there builds.
3. **`compress2` result.**
   - I chose `i32`. `i64` would also be accepted ("a result may be wider").
   - Either way, the constants must match it, because there are no implicit conversions. A mismatch is refused.
4. **Destination buffer.**
   - I chose `@dest: [u8] counted_by dest_len lent`, copied from the specification's example.
   - A `ptr` has no way to be produced from an array, so that alternative would likely be refused.
5. **`counted_by` naming an `@` out-parameter.**
   - The specification doesn't say whether the sibling may itself be `@`. I assumed it may.
   - If it may not, the tools would presumably refuse it.
6. **Read-only source.**
   - I chose `source: [u8] counted_by source_len lent` without `@`. The specification shows only the `@` form, and only for records does it say "lent without `@` is const".
   - Without `lent`, the declaration says C keeps the array, so a lend can't reach it. The specification doesn't say whether that's refused.
   - With `@`, the wrapper would need a mutable copy. It would be accepted and would go unnoticed.
7. **What "leaves the array exactly those `N`" means after C rewrites `dest_len`.**
   - It's ambiguous: `N` before the call or after it. I slice to the new length.
   - Not slicing, if `N` means the value before the call, returns trailing zeros. That goes unnoticed.
8. **Binding the `Z_*` constants, and their type.**
   - I bound them, as `i32`. Declaring them `i64` while comparing with an `i32` result is refused.
9. **Checking `level` in Heroes.** This was my design. Leaving it to zlib's `Z_STREAM_ERROR` also works.
10. **No doc comments on extern members.**
    - Each comment would need parameter lines, and `heroes doc`'s rule for them isn't stated.
    - Omitting them goes unnoticed.
11. **The type of `len()`.**
    - I assumed `i64`. If it's something else, `to_u64` and `slice` might be refused.
12. **The command list.**
    - `heroes test` and `heroes doc` are named in the text. A build command and a publish command are invented.
    - An invented command fails visibly. Version and name metadata are unspecified, so getting them wrong goes unnoticed in the text.
13. **Named arguments at the `compress2` call.**
    - Two parameters are `u64` and two are `[u8]`, so the names are mandatory.
    - Omitting them is refused.

## argument

The specification decides the code's hard parts. Declared widths are checked by clang, results may be wider, out-parameters take `@`, and the buffer is `counted_by`. A careful reader gets most of `zmini.hero` right. But the task is about publishing, and the text names neither a build nor a publish command. It doesn't say where a package's version lives, or that `heroes test` performs the clang check. It's also silent on C types whose width differs by platform: `uLong` is 64-bit on LP64 and 32-bit on Windows. A model passes the width check on its own machine and ships a declaration refused elsewhere. That isn't misleading, but it leaves the model guessing, so I object rather than veto.

## prediction

Of models given these same files:
- At least 80% declare `compressBound(u64) -> u64` and use `@` plus `counted_by` for the destination.
- At least 75% list `heroes test` as the first command.
- At least 70% answer item 3 with "refused at `heroes test`, before publishing", citing the clang-check sentence.
- At most 30% raise the platform width of `uLong`.
- At most 40% say outright that the specification names no publish command.
- At least 30% invent `heroes build` or `heroes publish` without flagging it as invented.

## condition

Any one of these results would change my verdict to approve:
- At least 80% of models given these files list the same command sequence without inventing commands, or say plainly that it's unspecified.
- A tool run shows that `heroes test` performs the clang check and refuses `-> i32`.
- The specification's toolchain defines a portable mapping for `unsigned long`.

This result would change it to veto: the tools accept `-> i32` at every command a model would run before publishing.

## context

Only `brief.md`, `task.md` and `spec.md` from this directory reached my context, along with the agent harness's own system framing. No other repository file, rule, memory or contract did. My knowledge of zlib itself (C types, return codes, the `0x78 0x9c` header bytes) comes from training, not from the files.