I only have a Read tool, so I can't create `report.md`. As the brief says to do in that case, the whole report follows.

# report.md

## answer

**1. `zmini.hero`**

```
# zmini: zlib's compression for Heroes programs, over `zlib.h`, linking `z`.

extern "zlib.h" link "z"
    function compressBound(sourceLen: u64) -> u64
    function compress2(
        @dest: [u8] counted_by destLen lent,
        @destLen: u64,
        source: [u8] counted_by sourceLen lent,
        sourceLen: u64,
        level: i32
    ) -> i32

# Compresses bytes into the zlib format, which zlib's `uncompress` reads back.
#
# - `data`: the bytes to compress.
# - `level`: 0 for none to 9 for the smallest output, or -1 for zlib's default.
function compress_bytes(data: [u8], level: i32) -> [u8]?
    if level < -1 || level > 9
        return fail(code: "bad_level", msg: f"level {level} is not between -1 and 9")
    src_len = to_u64(data.len())?
    out: [u8] @= []
    out_len @= compressBound(src_len)
    status = compress2(dest: @out, destLen: @out_len, source: data, sourceLen: src_len, level: level)
    if status != 0
        return fail(code: "zlib_error", msg: f"compress2 returned {status}")
    return ok(out.slice(from: 0, to: to_i64(out_len)?))

# A run that repeats four bytes comes out shorter than it went in, in the zlib format.
test "compress_bytes: a repeated run shrinks"
    data: [u8] @= []
    for i in range(from: 0, to: 1000)
        data @ data.push(to_u8(97 + i % 4).must())
    packed = compress_bytes(data: data, level: 9).must()
    assert packed.len() < data.len()
    assert packed[0] == 0x78

# A level outside -1 to 9 fails before zlib is called.
test "compress_bytes: a level outside -1 to 9 fails"
    match compress_bytes(data: [1, 2, 3], level: 12)
        .ok _ => assert false
        .err e => assert e.code == "bad_level"
```

**2. Commands before publishing 1.0.0, in order**

1. `heroes test zmini.hero`: compiles the module and runs its `test` blocks. The run fails if every test was skipped. Because the tests call `compress2` and `compressBound`, the `extern` group has to be compiled and linked against `z`. That is presumably where "clang checks every result type, constant and record field against that header" happens, but the spec never ties that check to a command (my inference).
2. `heroes doc zmini.hero`: prints what the module declares and documents. It refuses any doc comment whose `- \`name\`:` lines don't name every parameter once, in order. It also shows that the two tests are attached as `compress_bytes`'s examples.
3. Consumer smoke test, also `heroes test`: a scratch program next to a hand-written `heroes.toml` with `[dependencies.zmini]` and `path = "../zmini"`. Its file holds `function main()` with `use <zmini>/zmini` and a test calling `zmini.compress_bytes(...)`. This checks that the package resolves and compiles from the consumer's side, the way an index user will see it. The spec never shows a `path` entry's exact syntax or a `heroes add` form for one, so this layout is my guess.
4. Repeat 1 and 3 on every platform I support, Windows included. The width check is made against the header of the machine doing the build, so a declaration that's right on LP64 can still be refused on LLP64 (see choice points).

I have nothing to run for the publish step itself. The spec names no publish, build, check, format or lint command, and no manifest for a package's name and version. I'm not inventing one.

**3. `compressBound` declared `-> i32`**

On a 64-bit Linux or macOS machine, `uLong` is 64 bits and `i32` is narrower. It is refused when the module is compiled, which in my list is command 1, `heroes test`, so before publishing. It is refused again at command 3.

The answer rests on this sentence: *"clang checks every result type, constant and record field against that header, and a result may be wider than C's."* An `i32` isn't wider, so it's refused.

No sentence says which command runs this check. That `heroes test` compiles and checks the `extern` group is my inference: its tests call the function. No sentence says whether `heroes doc` checks it either.

On Windows, `uLong` is 32 bits unsigned. There `i32` has the same width with the other sign, and the result rule mentions only width, so whether it's refused is unclear. A publisher who never builds on Windows would not find out.

## verdict

**object**

## choice_points

1. **Width of `uLong`.** I chose `u64` for both the parameter and the result. The spec gives no way to declare a width per platform. On Windows the parameter `u64` is refused by the exact-width rule, so the package fails there. The publisher only finds out if they build there. Otherwise the consumer's build refuses it after publishing. The failure is loud, but it lands late.
2. **Read-only source buffer.** I chose `source: [u8] counted_by sourceLen lent` without `@`, by analogy with "a group's record … declared `lent` without `@`, is a pointer to const". The spec only shows `@md: [u8] counted_by N lent`, which is for when C writes. The alternative, `@source`, would force the caller to make a mutable copy and pad it. A third form, `ptr` plus `.ptr()`, only applies to a field. If my form isn't allowed, it is probably refused at compile time.
3. **When `N` is read for the in-out `destLen`.** "Leaves the array exactly those N" could mean N before the call (the bound) or after (the written length). I slice to `out_len` afterwards, which is correct under either reading. A model that skips the slice could ship trailing zero bytes without noticing, if N is the value before the call.
4. **Starting `dest` empty.** "The array's own then zeros" lets `[]` work. The alternative is a buffer filled up front with a loop. Both are correct, and nothing would complain either way.
5. **`lent` on `@destLen`.** I left it off, following the sqlite example's `@out`. Adding it is probably harmless. I can't tell whether either choice is refused.
6. **Named arguments.** `dest` and `source` share `[u8]`, and `destLen` and `sourceLen` share `u64`, so names are required. I named every argument. Leaving out the required names is refused, if the rule applies to `extern` functions. The spec implies it does but doesn't say so.
7. **Result type of `compress2`.** I chose `i32`. `i64` is allowed too ("a result may be wider"). Both work.
8. **Binding `Z_OK` and the other constants.** I didn't bind them: the task names only two functions, so I use literals `0` and `-1`. Binding them would also be checked by clang. The cost is unnoticed magic numbers.
9. **Wrapper name.** I chose `compress_bytes` rather than `compress` or `deflate`, to avoid colliding with zlib's own exported symbols at link time. The spec says nothing about symbol mangling. A collision would show up as a link error or as silently calling the wrong function. I can't tell which.
10. **Type of `len()`.** I assumed `i64` and convert with `to_u64(...)?`. If it is already `u64`, the call might still be accepted. Otherwise it's refused.
11. **Commands.** I used only `heroes test` and `heroes doc`. The other choice is to invent `heroes build` or `heroes publish`, which the spec doesn't define. Nothing in the spec would warn a model that invents them.
12. **Which command does the clang header check.** I assumed `heroes test`. If test builds skip it, a wrong width would go unnoticed until a consumer compiles.

## argument

The spec states the width rules exactly: exact width for parameters, wider allowed for results. It also documents the in-out buffer shape, so the `extern` group mostly writes itself. But publishing is a toolchain question, and the spec names only `heroes add`, `heroes doc` and `heroes test`. No build, publish or package-manifest command appears. It says clang checks the header, but not at which command. A model has to infer that `heroes test` performs the check, and will likely invent `heroes build` or `heroes publish`. The read-only `[u8]` parameter form isn't specified. Nor is how to deal with `uLong` changing width across platforms, which can let a package that passes on Linux break for Windows users. Those are guesses, not misdirection, so my verdict is object.

## prediction

Of models given these same files:
- At least 80% write `compressBound(u64) -> u64` and `@dest: [u8] counted_by destLen lent` with `@destLen: u64`.
- At most 40% write the `source` parameter the same way I did.
- At most 30% slice the output to `destLen`.
- About 60% invent a command the spec doesn't name (`heroes build`, `heroes publish` or `heroes check`).
- About 70% answer item 3 with "refused at compile/test, before publish", citing the clang sentence.
- At most 20% bring up the Windows `uLong` width.

## condition

I would change to approve if repeated runs show at least 80% of models matching all of the following without inventing commands:
- the same `extern` signatures, including the `source` form;
- the output slice;
- the command list;
- the item 3 answer.

I would change to veto if `heroes test` turns out not to run the clang check, or if my `source` form is accepted but passes the wrong bytes. A wrong width or a bad buffer would then get published unnoticed, so the spec would be misleading rather than incomplete.

## context

Apart from these files, the only things in my context were the agent system prompt (Claude Agent SDK, the working-directory path, the date) and the user's instruction. No other rule, memory, contract or project document (for example CLAUDE.md) reached my context. I read only `brief.md`, `task.md` and `spec.md`.