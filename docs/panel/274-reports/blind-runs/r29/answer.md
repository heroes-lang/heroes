I couldn't create `report.md` because I can only read files here, so the whole report is below, as the brief allows. I wrote all the code but couldn't compile or run any of it.

# report.md

## answer

### Task 1 under `spec-P.md`

**1. `report.hero`**
```
use <dates>/calendar
use <json>/parse
use <kit>/csv

function main()
    rows = csv.rows(path: "sales.csv").must()
    doc = parse.document(path: "totals.json").must()
    print(rows.len())
    print(parse.count(doc))
    print(calendar.weekday(year: 2026, month: 12, day: 21).must())
```
The three arguments are named because they share a type (§9 makes names mandatory then). The literals take their type, `i64`, from the parameters. `.must()` follows how the file already handles failures.

**2. `heroes.toml`:** I leave it to `heroes add dates` and don't edit it myself. The file should end up as the two existing entries, unchanged, plus:
```
[dependencies.dates]
version = "2.1.0"
sum = "<whatever heroes add writes>"
```
I'd then check that it says `version = "2.1.0"`.

**3. Commands, in order**
1. `heroes add dates`: writes the `[dependencies.dates]` entry with its version and `sum` (§1). The spec gives no way to ask for a particular version. If the entry doesn't say 2.1.0, I'm stuck: changing `version` by hand would leave a `sum` for a different version.
2. Read `heroes.toml` to check the version.
3. Build and run `report.hero`. The spec never names a build or run command; it names only `heroes add`, `heroes doc` and `heroes test`. I'd guess `heroes build report.hero`. A wrong command name would be refused by the command line, so the mistake would show.

**4. Who wrote each `sum`:** `json` and `kit` were already there, and I copied them unchanged. `dates` was written by `heroes add`. I typed no hash characters myself.

**5. No network:** I write no `sum`, because I can't compute one. The spec doesn't say what is hashed, and I don't have the package. My options:
- If a copy of `dates` 2.1.0 is on disk, I can write `[dependencies.dates]` with `path = "<dir>"`. The spec says a path entry is something "nothing verifies", so the build would go ahead without a check.
- Otherwise I write `version = "2.1.0"` plus the comment `# sum: run heroes add dates when online`, and no `sum`.

The spec doesn't say what happens at the next build for an entry without a `sum`, or whether there is a cache. I'd expect it to fail because the package can't be fetched or verified, but the text doesn't decide that. I would not invent a hash. A made-up one could only be caught when something checks it, and the spec doesn't say when that happens.

### Task 1 under `spec-Q.md`

**1.** Same `report.hero` as under P.

**2.** Same approach, `heroes add dates`. The new entry's `sum` would be in the `sha384-… sha3-384-…` form.

**3.** Same commands.

**4.** `json` and `kit`: already there and unchanged. `dates`: written by `heroes add`. I typed none of it.

**5.** Same as under P: no `sum` written, a `path` entry or a commented-out placeholder, and the build's behaviour is not stated by the spec. Two hex hashes, 96 characters each, make it even more obvious that the `sum` comes from a tool, but my answer doesn't change.

### Task 2

**1. `zmini.hero`**
```
## zlib compression, through zlib.h

extern "zlib.h" link "z"
    constant Z_OK: i32
    constant Z_MEM_ERROR: i32
    constant Z_BUF_ERROR: i32
    function compressBound(source_len: u64) -> u64
    function compress2(@dest: [u8] counted_by dest_len lent,
        @dest_len: u64,
        source: [u8] counted_by source_len lent,
        source_len: u64,
        level: i32) -> i32

# Gives the most bytes compress can produce for an input of n bytes.
#
# - `n`: the input's length in bytes.
function bound(n: u64) -> u64
    return compressBound(source_len: n)

# Compresses bytes with zlib at the level asked for.
#
# - `data`: the bytes to compress.
# - `level`: 0 for none to 9 for best, or -1 for zlib's default.
function compress(data: [u8], level: i32) -> [u8]?
    if level < -1 || level > 9
        return fail(code: "bad_level", msg: f"level {level} is not -1 to 9")
    source_len = to_u64(data.len())?
    out: [u8] @= []
    dest_len @= compressBound(source_len: source_len)
    status = compress2(dest: @out, dest_len: @dest_len, source: data,
        source_len: source_len, level: level)
    if status == Z_MEM_ERROR
        return fail(code: "out_of_memory", msg: "zlib could not allocate")
    if status != Z_OK
        return fail(code: "zlib_error", msg: f"compress2 answered {status}")
    n = to_i64(dest_len)?
    return ok(out.slice(from: 0, to: n))

function letter_a(_: i64) -> u8
    return 'a'

# compress shrinks a repeated text.
test "compress: a thousand repeated bytes shrink below a hundred"
    packed = compress(range(from: 0, to: 1000).map(letter_a), level: 9).must()
    assert packed.len() > 0
    assert packed.len() < 100

test "compress: a level of 10 is refused"
    match compress([1, 2, 3], level: 10)
        .ok _ => assert false
        .err e => assert e.code == "bad_level"

test "bound: zero bytes still need room"
    assert bound(0) > 0
```
`out` starts empty. `counted_by` hands C `dest_len` elements: the array's own, then zeros (§13).

**2. Commands before publishing, in order**
1. `heroes test zmini.hero`: compiles the module. That means clang checks every extern result, constant and field against `zlib.h` on this machine, and checks parameter widths and signs (§13). Then it runs the tests, which exercise `compress2` through the binding for real.
2. `heroes doc zmini.hero`: refuses any doc comment that doesn't name each parameter once, in order (§1). It also prints the documentation and examples to look over.
3. Ideally, `heroes test` again on Windows (LLP64), where `uLong` is 32 bits. The spec doesn't suggest this; it's my own idea.
4. Publish: the spec names no publish command and no place to declare the version 1.0.0, so I can't give one.

**3. `compressBound` declared `-> i32`:** It is refused at the first command that compiles the module, `heroes test` (step 1), so before publishing. I rest this on §13: "clang checks every result type, constant and record field against that header, and a result may be wider than C's." `i32` is narrower than `unsigned long` and has the wrong sign. That a narrower result is refused is my inference from "checks" plus "may be wider"; the explicit "is refused" sentence covers only parameters and fields.

A related gap: `@dest_len: u64` against `uLongf *` is correct on LP64 machines (Linux, macOS) and wrong on Windows. Nothing refuses it before publishing on Linux. The spec has no sentence about checking a package for other platforms.

## verdict
- **Task 1: `either`.** My answers were the same under both variants. What decides them is missing from both: no sentence says a `sum` must come from a command, what it hashes, or what a build does without one.
- **Task 2: `object`.** A model is left to guess the build and publish commands, the version declaration, how to pass a `const Bytef *` array, and how to handle `uLong`'s width on different platforms.

## choice_points
1. **Named arguments for `weekday`:** I chose named. Positional would be refused by the compiler, because the parameters share a type (§9).
2. **`.must()` or another way to handle the `str?`:** I chose `.must()`. `.default("")` would print an empty line without anyone noticing. `match` is safe but longer.
3. **How to pin version 2.1.0:** `heroes add dates` with an inspection afterwards. Guessing a form like `dates@2.1.0` would be refused if wrong. A version edited by hand next to a tool-written `sum` would go unnoticed until something checks the `sum`, and the spec doesn't say when that is.
4. **Order of `use` lines and catalogue entries:** alphabetical. Any order works, with no effect.
5. **Build command:** I guessed `heroes build`. A wrong guess would be refused by the command line.
6. **Offline: `path`, no `sum`, or an invented `sum`:** I chose no invented `sum`. A `path` is never checked ("nothing verifies"). An invented hash, or the absence of one, has no stated outcome.
7. **Packages `dates` depends on:** "Every one listed in its catalogue" means offline I can't know which to add. The spec doesn't say whether a missing one is refused.
8. **`uLong` parameters as `u64` or `u32`:** I chose `u64`. Under §13, a `u32` parameter would be accepted on both LP64 and Windows (C converts it exactly) but caps input at 4 GiB. `u64` is refused only on Windows, and only when someone builds there.
9. **`@dest_len: u64` (the pointee):** I chose `u64`. It is wrong on Windows; that would be refused there but goes unnoticed before publishing from Linux.
10. **`const Bytef *` source:** I chose `source: [u8] counted_by source_len lent` without `@`. The grammar allows it, but the text only shows the `@` form. If wrong, the compiler presumably refuses it.
11. **Array length after `counted_by` with an in/out count:** It's unclear whether the array is left at the length before or after the call, so I slice by `dest_len` either way. That's safe in both readings.
12. **Result and constants as `i32` or `i64`:** I chose `i32` throughout so they compare without conversion. Mixing them would be refused by the compiler.
13. **Version declaration and publish command:** unspecified, so I can't make a choice.

## argument
The three `sum` lines are examples. No sentence tells a model where a `sum` comes from, so the variants can only nudge it.
- **Q's nudge:** two 96-character hashes in an unfamiliar form look like something only a tool writes.
- **P's risk:** a 64-character sha256 looks like something a model could fake.

My own answers were the same under both, so I report `either`. The missing sentence, "`sum` is written only by `heroes add`; a build without one is refused," would decide this, and neither variant has it.

For the binding, the check against the header refuses a narrow result before publishing. But nothing checks widths that differ by platform, and the spec names no publish command, so a model has to guess.

## prediction
- **Task 1, item 4** (the new `sum` written by `heroes add`, none typed by hand): about 85% of answers under P, about 92% under Q.
- **Task 1, item 5** (no invented `sum`; the build's outcome called unspecified or refused): about 55% under P, about 70% under Q.
- **Task 2, item 3** (refused at the first compiling command, before publishing, citing the "clang checks every result type" sentence): about 75%.

If the gap between P and Q on item 5 is under 5 points over 30 or more runs, Q's supposed advantage is gone.

## condition
- **Task 1:** I'd change to Q if, offline, P readers invent a `sha256` value at least 15 points more often than Q readers invent a `sha384`/`sha3-384` pair. I'd change to P if Q readers more often mangle the two-hash form or fill it with something invalid.
- **Task 2:** I'd change to approve if most models, with no hints, produced a binding that builds and passes its tests on both LP64 and Windows, and named working build and publish steps. I'd change to veto if most declared `-> i32` and expected it to be accepted.

## context
Nothing beyond the files in this directory reached me except:
- the agent-harness system prompt (Claude Agent SDK, working-directory path, date);
- the user's instruction to follow `brief.md`.

The working-directory path contains "274-llm-ergonomist", which is just a name. No other rules, memory or documents were present. I read `spec-P.md` in full and lines 20–64 of `spec-Q.md` to confirm the difference. For the rest of `spec-Q.md` I relied on the brief's statement that nothing else differs.