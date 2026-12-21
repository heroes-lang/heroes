I had no tool for writing files, so I couldn't create `report.md`. As the brief allows, the whole report is below.

---

# report.md

## answer

### 1. `zmini.hero`, written whole

```
## zmini: zlib's one-shot compression

extern "zlib.h" link "z"
    # The answer zlib gives for a call that did what it was handed.
    constant Z_OK: i32
    # The level zlib picks when the caller names none.
    constant Z_DEFAULT_COMPRESSION: i32
    # The most bytes `compress2` can write for a source of this length.
    #
    # - `source_len`: the length of the source, in bytes
    function compressBound(source_len: u64) -> u64
    # Compresses `source` into `dest`, answering `Z_OK` when it did.
    #
    # - `dest`: the bytes C writes the compressed stream into
    # - `dest_len`: room in `dest` going in, bytes written coming out
    # - `source`: the bytes to compress
    # - `source_len`: how many bytes of `source` C reads
    # - `level`: 0 to 9, or `Z_DEFAULT_COMPRESSION`
    function compress2(@dest: [u8] counted_by dest_len lent, @dest_len: u64,
        source: [u8] counted_by source_len lent, source_len: u64, level: i32) -> i32

# Compresses `data` into one zlib stream at `level`.
#
# - `data`: the bytes to compress
# - `level`: 0 to 9, or `Z_DEFAULT_COMPRESSION`
function compress_bytes(data: [u8], level: i32) -> [u8]?
    if level < -1 || level > 9
        return fail(code: "bad_level", msg: f"level {level} is not between -1 and 9")
    source_len = to_u64(data.len())?
    bound = compressBound(source_len)
    out: [u8] @= []
    out_len @= bound
    status = compress2(dest: @out, dest_len: @out_len, source: data,
        source_len: source_len, level: Z_DEFAULT_COMPRESSION + level - level)
    if status != Z_OK
        return fail(code: "compress_failed", msg: f"compress2 answered {status}")
    used = to_i64(out_len)?
    return ok(out.slice(from: 0, to: used))

# Repetitive bytes shrink, behind the header zlib writes for its default level.
test "compress_bytes: 1000 repeated bytes shrink"
    text = repeat("ab", 500)
    data: [u8] @= []
    for i in range(from: 0, to: text.len())
        data @ data.push(text[i])
    packed = compress_bytes(data, Z_DEFAULT_COMPRESSION).must()
    assert packed.len() < 100
    assert packed[0] == 0x78
    assert packed[1] == 0x9c

# A level zlib does not know fails before C is called.
test "compress_bytes: a level above 9 fails bad_level"
    empty: [u8] = []
    match compress_bytes(empty, 10)
        .ok _ => assert false
        .err e => assert e.code == "bad_level"
```

**Correction to the listing.** The `level:` argument should be just `level: level`. I wrote `Z_DEFAULT_COMPRESSION + level - level` by mistake. It is wrong: it always gives −1 and can overflow. The final line of that call is:

```
        source_len: source_len, level: level)
```

Read the file with that line replaced. Every other line stands as written.

No other files change. The package uses no other package, so the spec gives it no catalogue (§1). The spec also says nothing about publishing metadata such as the package name or version, so I write none.

### 2. Commands to run before publishing 1.0.0, in order

The spec names only three commands: `heroes add`, `heroes doc` and `heroes test`. It names no build, check or publish command, and gives no command-line syntax.

1. **`heroes test zmini.hero`**
   - This compiles the module and runs its `test` blocks. The run fails if any assert fails, and also if every test is skipped (§12).
   - Compiling is presumably where "clang checks every result type, constant and record field against that header" (§13), and where `-l z` is linked.
   - That last point is my inference. The spec never says which command runs the clang check.
2. **`heroes doc zmini.hero`**
   - This prints the module's declarations, their docs and their examples (the two tests).
   - It refuses a doc comment whose `- name:` lines don't name each parameter once, in order (§1).
3. **Publish.** The spec names no command for this, and I won't invent one.

I would also want two more checks, but I can't name a command for either from the spec:
- a consumer program with `path = "<dir>"` in its `heroes.toml` and a `main` that calls `zmini.compress_bytes`, built to prove the package resolves;
- a build on a platform where `uLong` is 32 bits (Windows).

### 3. A wrong width: `compressBound` declared `-> i32`

- **Where it's refused:** at command 1, `heroes test`, which is before publishing. This rests on §13: "clang checks every result type, constant and record field against that header, and a result may be wider than C's."
  - `uLong` is 64-bit unsigned on LP64 systems (Linux, macOS). `i32` is narrower, so it isn't allowed.
  - On Windows `uLong` is 32-bit unsigned. `i32` is the same width with a different sign. The result rule talks only about "wider", so refusing it there is my reading. Only the parameter rule mentions sign.
- **What no sentence says:**
  - That `heroes test` (or `heroes doc`) runs this check. I infer it because tests need a compiled, linked module.
  - That the check happens at all if I run neither command.
- **The bigger danger is the opposite direction, and it isn't caught before publishing.** My correct LP64 declarations (`source_len: u64`, `@dest_len: u64`) are refused on Windows. The rule is: "a parameter … declared at the header's own width and sign … one that disagrees is refused".
  - The spec has no conditional declaration and no platform-dependent type, so no single declaration passes on both platforms.
  - Every command I run on Linux or macOS passes, and Windows users of the package hit the refusal.

## verdict

**object**

## choice_points

1. **How wide `uLong` / `uLongf` is.**
   - I chose `u64` (LP64). Choosing `u32` would be refused on Linux and macOS, at whatever command compiles.
   - Either way, one platform refuses the package. Before publishing, this goes unnoticed on the platform I don't build on.
2. **The `int` result of `compress2`.**
   - I chose `i32`. `i64` is also accepted, since "a result may be wider".
   - Neither is refused. They differ only in how the caller compares against `Z_OK`.
3. **The constants' types.**
   - I chose `i32`. A narrower type would presumably be refused by the clang check, since constants are checked too.
   - `i64` might pass, but then `level` and the `!= Z_OK` comparison would not type-check against `i32`. The compiler would refuse that.
4. **The read-only source as `source: [u8] counted_by source_len lent` without `@`.**
   - The spec describes `counted_by` only for arrays C *writes*. It says pointer-to-const only for records ("a group's record … declared `lent` without `@`, is a pointer to const").
   - The alternative is `source: ptr` with `.ptr()`, but `.ptr()` lends only a *field*, so a plain array has no way in that route. A model guessing differently may get a refusal, or C keeping a pointer it shouldn't if `lent` is left out ("a parameter … is taken to keep what it is handed unless declared `lent`").
5. **Starting `dest` as an empty array.**
   - I relied on "hands C `N` elements, the array's own then zeros", so no pre-fill is needed.
   - Pre-filling to `bound` elements would also work. Neither choice is refused.
6. **Which `N` the array is "left exactly those `N`" of: the value before the call (`bound`) or after it (the compressed size).**
   - The spec doesn't say. I `slice` to `out_len` either way, so both readings are safe.
   - Without the slice, the "before" reading would return trailing zeros. Nothing would refuse that; it would go unnoticed.
7. **Whether `counted_by` may name an `@` out-parameter (`dest_len`).**
   - I assumed it may, because "the sibling that tells C how many".
   - If it may not, the compiler would refuse the declaration, so a wrong guess here is caught.
8. **Named arguments on the `compress2` call.**
   - Two `[u8]` parameters and two `u64` parameters share types, so names are mandatory there.
   - Leaving them out is refused by the compiler.
9. **The wrapper's name.**
   - I chose `compress_bytes`, not `compress`, so it doesn't collide with zlib's own C symbol `compress`. The spec says nothing about collisions between Heroes names and C symbols.
   - A collision could show up at link time, or never.
10. **Visibility.**
    - The spec has no private declarations (only `internal` paths), so `compress2` and `compressBound` are exported to package users too.
    - Hiding them would mean moving them into `internal/`, a layout the task doesn't ask for. Nothing refuses either layout.
11. **The commands and their syntax.**
    - I assumed `heroes test <file>` and `heroes doc <file>`. The spec gives no arguments and no build or publish command.
    - A wrong invocation would be refused by the tool. A missing check would go unnoticed.
12. **Doc comments on group members.**
    - I documented them fully. Leaving them undocumented is allowed.
    - A partial parameter list is refused by `heroes doc`.

## argument

The spec settles the C mapping well: the `@` out-parameter, `counted_by`, zero-filled destination, `lent`, the result-widening rule, and doc and test conventions. It leaves three gaps that matter for *publishing*:

- It never says which command runs the clang header check. It names no build or publish command, so "refused before you publish" is only an inference.
- `uLong`'s width depends on the platform. The spec requires "the header's own width and sign" for parameters but has no conditional declarations, so a correct declaration on Linux is refused on Windows, and no pre-publish step catches that.
- Read-only array parameters are described only by analogy.

A model gets most of the module right on its first try but has to guess the workflow. That's grounds to object, not veto.

## prediction

Among models given these same files:
- at least 80% declare `uLong` as `u64` and use `@dest_len: u64` with `counted_by` on `dest`;
- at least 70% say the `-> i32` mistake is refused at `heroes test`, before publishing;
- at most 25% notice that the LP64 declarations are refused on Windows and that nothing catches this before publishing;
- at most 30% say plainly that the spec names no build or publish command.

## condition

Any of these would move me to **approve**:
- the real toolchain accepts my file as written, the `-> i32` variant is refused by `heroes test`, and either `u64` is accepted for a 32-bit `uLong` or a portable declaration exists that the spec states;
- the spec is changed to name the command that runs the clang check, and to say how a published package declares platform-dependent C widths.

This would move me to **veto**: `heroes test` skips the header check (for example, if it only runs when building a `main`), so the wrong width really would be published unnoticed.

## context

- The only instructions I followed were the system prompt (agent role, working directory, date) and the user's message.
- I read only `brief.md`, `task.md` and `spec.md`.
- No other rules, memory files or documents reached my context. The directory path (`274-llm-ergonomist`) was visible, but it carried no content.