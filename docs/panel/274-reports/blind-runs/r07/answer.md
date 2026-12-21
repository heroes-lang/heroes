I couldn't write `report.md` because I can only read files here, so the whole report follows, as the brief allows.

# report.md

## answer

**1. `zmini.hero`**

```
# zmini: zlib's one-shot compression, for programs that hold their bytes in a `[u8]`.

## Binding

extern "zlib.h" link "z"
    # The most bytes `compress2` can write for a source of this many bytes.
    #
    # - `source_len`: how many bytes the source holds
    function compressBound(source_len: u64) -> u64
    # Compresses `source` into `dest` and answers zlib's status, 0 being Z_OK.
    #
    # - `dest`: the buffer zlib writes into
    # - `dest_len`: the room in `dest` on the way in, the bytes written on the way out
    # - `source`: the bytes to compress
    # - `source_len`: how many bytes `source` holds
    # - `level`: zlib's level, -1 for its default, else 0 to 9
    function compress2(@dest: [u8] counted_by dest_len lent, @dest_len: u64 lent, source: [u8] counted_by source_len lent, source_len: u64, level: i32) -> i32

## Functions

# The most bytes `compress` can answer for an input of this many bytes.
#
# - `n`: how many bytes the input holds
function max_compressed_size(n: u64) -> u64
    return compressBound(n)

# Compresses `data` with zlib at `level`, failing `bad_level`, `out_of_memory` or `zlib_error`.
#
# - `data`: the bytes to compress
# - `level`: zlib's level, -1 for its default, else 0 to 9
function compress(data: [u8] lent, level: i32) -> [u8]?
    if level < -1 || level > 9
        return fail(code: "bad_level", msg: f"level {level} is not -1 or 0 to 9")
    n = to_u64(data.len())?
    dest_len @= compressBound(n)
    out: [u8] @= []
    status = compress2(dest: @out, dest_len: @dest_len, source: data, source_len: n, level: level)
    if status == -4
        return fail(code: "out_of_memory", msg: "zlib could not allocate")
    if status != 0
        return fail(code: "zlib_error", msg: f"compress2 returned {status}")
    written = to_i64(dest_len)?
    return ok(out.slice(from: 0, to: written))

# compress: a run of one byte shrinks to a small fraction of itself.
test "compress: a run of one byte shrinks"
    s = repeat("a", 1000)
    data: [u8] @= []
    for i in range(from: 0, to: s.len())
        data @ data.push(s[i])
    packed = compress(data: data, level: 9).must()
    assert packed.len() < 100
    assert to_u64(packed.len()).must() <= max_compressed_size(1000)

test "compress refuses a level zlib does not know"
    code = match compress(data: [], level: 12)
        .ok _ => ""
        .err e => e.code
    assert code == "bad_level"
```

I wrote no `heroes.toml`. Section 1 says "a program that uses no package has no catalogue", and `zmini` uses none. The spec says nothing about where a package's own name or version is declared, so I wrote no metadata. That was my decision, not the text's.

**2. Commands before publishing 1.0.0, in order**

1. `heroes doc zmini.hero`: prints the declarations, their docs and their examples. It refuses any doc comment whose `- \`name\`:` lines don't name each parameter once, in order (§1). It checks documentation only. Nothing in the spec says it compiles or checks the extern group.
2. `heroes test zmini.hero`: runs the `test` blocks (§12). To run them it must build the module and link `z`. That is the only command I can reach that would make the compiler check the extern group against `zlib.h` (§13: "clang checks every result type…"). The spec never says which command runs that check. I'm inferring it happens at compile time. The spec also says "the file you compile holds `function main()`", and this module has none. Whether `heroes test` accepts a module without `main` is my guess.
3. The spec names **no** build, check, lint, pack, sum or publish command. `heroes add` is for the consumer side. I'd stop here and not invent one. Two things stay unverified on my side: the `sum` a consumer's catalogue will pin, and any build on another platform. (See choice point 1: my `u64` for `uLong` is refused on LLP64 Windows, and no command I can run on macOS or Linux would show that.)

**3. `compressBound` declared `-> i32`**

The tools refuse it at command 2, `heroes test`, because that is the command that compiles the extern group. So yes, it is refused before I publish, but only because I run `heroes test` and wrote tests. `heroes doc` gives no sign of checking it.

I rest this on §13: "clang checks every result type, constant and record field against that header, and a result may be wider than C's." `i32` is narrower than `unsigned long` on LP64 and has a different sign on LLP64, so it is not "wider" on either. No sentence says *which command* runs that check, or that publishing requires it. "Before you publish" therefore rests on my inference, not on the text.

If the wrong width were on a **parameter**, the rule is a different sentence: "one that disagrees is refused, except a parameter C converts exactly". Under that rule, `source_len: i32` might be *accepted*, since C converts int to unsigned long exactly for non-negative values.

## verdict

**object**

## choice_points

1. **Width of `uLong`/`uLongf *`.** I chose `u64`, which is exact on LP64. On LLP64 Windows, `unsigned long` is 32 bits.
   - The `@dest_len` pointee has no exact-conversion exception, so it is refused there by clang. But that only happens on a Windows consumer's build, after publishing, so for me it goes unnoticed.
   - `u32` parameters would pass on both platforms ("C converts exactly"), but they cap input at 4 GiB and the pointee is still refused on LP64.
   - The spec has no type for "C's `unsigned long`".
2. **Result `-> u64` / `-> i32`.** I chose exact widths. "A result may be wider" would allow `i64` for `compress2`. Either one works, and a narrower one is refused.
3. **`dest` as `@[u8] counted_by dest_len lent` with an empty array.** I relied on "the array's own then zeros" to get a zeroed buffer of `dest_len` bytes. The alternative was pre-filling it. Either works.
4. **`counted_by` naming an `@` out-parameter sibling.** The spec says "the sibling that tells C how many" but never says whether a pointer sibling qualifies. If it doesn't, I assume the tools refuse it.
5. **Length the array is left at.** "Leaves the array exactly those N" is ambiguous: N before the call or after C rewrites `dest_len`? I slice to `dest_len` afterwards, which is correct either way. Without the slice, the "before" reading would return trailing zeros, and nothing would flag it.
6. **`source` as a non-`@` `[u8] … lent`.** The spec only describes C *writing* arrays. The options were:
   - a non-`@` `[u8] … lent`, which the grammar allows (my choice);
   - `@source`, which forces the caller to have a cell;
   - `cstr`, which aborts at runtime on the first zero byte, so binary data would fail unnoticed until it ran.
7. **`lent` on `@dest_len`.** I added it because "taken to keep … unless declared `lent`". The sqlite example omits it. Without it, I'd guess the tools would restrict the call rather than miss anything.
8. **Binding `Z_OK` and the other status macros as `constant`s.** I didn't, because the task names two functions. The cost is magic numbers (`0`, `-4`), which a wrong value would leave unnoticed.
9. **Type of `len()`.** The spec never states it. I assumed `i64` and convert with `to_u64(...)?`. If I'm wrong, it's a type error and the tools refuse it.
10. **The commands themselves.** None is specified beyond `doc`, `test` and `add`. A wrong guess about which command checks the extern group goes unnoticed until a consumer builds.

## argument

The spec settles item 3's *refusal*: results are checked by clang and may only be wider. A model writing the binding gets the widths right on its first try. But it never says *when* the check runs, never names a build or publish command, and has no way to write a platform-dependent C width. So "refused before publishing" rests on running `heroes test`, which is an inference, and a Windows-only refusal of `uLongf *` passes every check a publisher on LP64 can run. The array-parameter rules (`counted_by` an out-sibling, the length left after the call, a const source) are also left to guess. The model is left to guess, not misled, so the verdict is object, not veto.

## prediction

Of models given these three files:
- ≥80% will cite the §13 "clang checks every result type… a result may be wider" sentence and say the `-> i32` is refused.
- ≤35% will also state that the spec names no command that performs the check or a publish step.
- ≤15% will notice the LLP64 `uLong` problem.
- ≥50% will invent at least one command not in the spec (e.g. `heroes build` or `heroes publish`).

## condition

I would change to **approve** if, in a run of ~20 models, ≥80% gave correct, compiling bindings, named only `heroes doc` and `heroes test` (or correctly flagged the missing commands), and placed the refusal at the compile step. I would change to **veto** if most models wrote `cstr` for the source, or claimed `heroes doc` catches the width, and pointed to spec text for it.

## context

Only `brief.md`, `spec.md` and `task.md` in this directory reached my context, plus the system and user prompts (the working directory, the date, and the instruction to follow the brief). No other rule, memory or document did.