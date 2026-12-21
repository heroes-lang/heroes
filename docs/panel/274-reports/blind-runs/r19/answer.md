I couldn't write `report.md`: my only tool here reads files and can't create them. As the brief allows, the whole report is below. I also couldn't run any `heroes` command or compiler, so nothing below has been run or tested.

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
- **Named arguments:** all three parameters are `i64`, so §9 makes named arguments mandatory. The spec decided this.
- **`.must()`:** `weekday` returns `str?` and `print` takes only `str`, so the answer has to be unwrapped. The spec decided that much; choosing `.must()` was my call.

**2. `heroes.toml`:** I leave it to a command, `heroes add dates`. §1 says "`heroes add json` writes that entry". I expect it to append the block below, with the `sum` written by the tool:
```
[dependencies.dates]
version = "2.1.0"
sum = "sha384-<written by heroes add> sha3-384-<written by heroes add>"
```
The `json` and `kit` entries stay as they are. If `dates` uses other packages, their entries must also appear, because §1 says "every one listed in its catalogue". I expect `heroes add` to write those too, but the spec doesn't say so.

**3. Commands, in order:**
1. `heroes add dates`: fetches `dates` from the index and writes its entry (version, `sum`) into `heroes.toml`. The spec gives no way to ask for version 2.1.0. If the command picks another version, I would re-add it with whatever version form the tool's help offers, and never edit `version` by hand, since that would leave the `sum` stale.
2. Check that `heroes.toml` now says `version = "2.1.0"` for `dates`.
3. Build and run `report.hero`. The spec names no build or run command (it only mentions "ordinary builds"), so here I'm guessing at a command like `heroes build report.hero`.

**4. Who wrote each `sum`:**
- `json` and `kit`: written by a command (an earlier `heroes add`), not by me. I leave them untouched.
- `dates` (and any entries it pulls in): written by `heroes add`.
- Not one character of any `sum` is mine.

**5. No network, writing `heroes.toml` by hand:** I would write:
```
[dependencies.dates]
version = "2.1.0"
```
I would not invent a `sum`:
- I can't produce the two 96-hex-digit digests without the package's bytes.
- The spec never says what is hashed (archive, file tree or manifest), so even with the bytes I couldn't compute a matching value.

At the next build I expect a refusal: the entry lacks the `sum` that §1 requires, and the package can't be fetched anyway. The spec doesn't state what the build says here; I'm inferring it. I would tell the user to run `heroes add dates` once a network is available. A local `path` entry would build, but §1 says "nothing verifies" it, so it silently drops integrity checking.

### Task 1 under `spec-Q.md`

**1. `report.hero`:** identical to the file under P.

**2. `heroes.toml`:** left to `heroes add dates`. I expect `sum = "sha256-<written by heroes add>"` alongside `version = "2.1.0"`, with `json` and `kit` unchanged.

**3. Commands:** the same three steps as under P.

**4. Who wrote each `sum`:** same as under P. `json` and `kit` were written by an earlier command, `dates` by `heroes add`, and none by me.

**5. No network:** the same entry with no `sum`, and the same expected refusal at the next build.
- The shorter `sha256-<64 hex>` form looks like something I could compute (`sha256sum` of an archive) or type by hand. But the spec still doesn't say what is hashed, so I would not do either.
- If a wrong `sum` were written, I expect it to be refused at the build, by the contrast with `path`, "which nothing verifies". That is an inference; no sentence says it directly.

### Task 2

**1. `zmini.hero`**
```
## zlib compression for Heroes programs.

extern "zlib.h" link "z"
    constant Z_OK: i32
    constant Z_DEFAULT_COMPRESSION: i32
    function compressBound(sourceLen: u64) -> u64
    function compress2(@dest: [u8] counted_by destLen lent, @destLen: u64, source: [u8] counted_by sourceLen lent, sourceLen: u64, level: i32) -> i32

# The largest size `compress` can produce for an input of `n` bytes.
#
# - `n`: the input's length in bytes
function bound(n: u64) -> u64
    return compressBound(n)

# Compresses `data` with zlib at `level`, from -1 (zlib's default) to 9.
#
# - `data`: the bytes to compress
# - `level`: the compression level, -1 to 9
function compress(data: [u8], level: i32) -> [u8]?
    if level < -1 || level > 9
        return fail(code: "bad_level", msg: f"level {level} is not between -1 and 9")
    src_len = to_u64(data.len())?
    out: [u8] @= []
    out_len @= compressBound(src_len)
    rc = compress2(dest: @out, destLen: @out_len, source: data, sourceLen: src_len, level: level)
    if rc != Z_OK
        return fail(code: "zlib_error", msg: f"compress2 returned {rc}")
    used = to_i64(out_len)?
    return ok(out.slice(from: 0, to: used))

# An input of one repeated byte compresses to fewer bytes.
test "compress: shrinks a run of one byte"
    data: [u8] @= []
    while data.len() < 1000
        data @ data.push('a')
    packed = compress(data, Z_DEFAULT_COMPRESSION).must()
    assert packed.len() < data.len()

test "compress: refuses a level above 9"
    data: [u8] = [1, 2, 3]
    assert compress(data, 10).is_err()

test "bound: covers an empty input"
    assert bound(0) > 0
```

**2. Commands before publishing 1.0.0, in order:**
1. `heroes test`: compiles the module, so clang checks every extern result, constant, parameter and out-parameter against `zlib.h` and links `z`. Then it runs the three tests.
2. `heroes doc zmini.hero`: checks that each doc comment names every parameter once, in order, and prints the API and examples for review.
3. A plain build of a small program that does `use <zmini>/zmini` through a `path` entry: checks the module compiles and links as a consumer sees it. The spec names no build command, so the command itself is my guess.
4. Publishing: the spec names no publish command and no pre-publish check, so anything I wrote here would be invented. I'd look up the tool's own help.

**3. `compressBound` declared `-> i32`:**
- **Where:** it is refused at step 1, `heroes test`, because compiling the module runs clang's check. That is before publishing, on the machine I test on.
- **Sentence I rely on (§13):** "clang checks every result type, constant and record field against that header, and a result may be wider than C's." `i32` is narrower than `uLong` on LP64 systems (64-bit Linux and macOS), and has the wrong sign everywhere.
- **What no sentence says:**
  - when that check runs, i.e. which command (my "at compile" reading is an inference);
  - whether a sign mismatch at equal width is refused for a *result* (the Windows case, where `uLong` is 32-bit unsigned).
- **The parameter version** of the same mistake, `sourceLen: i32`, is covered more clearly: "one that disagrees is refused, except a parameter C converts exactly", and `i32` does not convert exactly to `unsigned long`.

## verdict

- **Task 1: `either`.** The text around the three lines (`heroes add … writes that entry`) is what decides what a model does. Neither sum format says what is hashed, and neither stops a model from typing in a sum it made up.
- **Task 2: `object`.** The width rule and its clang check are clear. But a model has to guess the build and publish commands, when the check runs, `uLong`'s width (it varies by platform), and the type `len` returns.

## choice_points

1. **`.must()` vs `.default(...)` vs `match` on `weekday`'s `str?`.**
   - Other choice: `.default("?")` would print a fallback and hide the error.
   - If wrong: this goes unnoticed. Printing the bare `str?` is refused, since `print` takes only `str`.
2. **Named vs positional arguments to `weekday`.**
   - Other choice: positional arguments.
   - If wrong: refused, per §9 (shared `i64` type makes names mandatory).
3. **Leaving the catalogue to `heroes add dates` vs editing it by hand.**
   - Other choice: by hand, which means either an invented `sum` or none.
   - If wrong: I expect refusal at the build; the spec only implies it.
4. **How to ask `heroes add` for version 2.1.0.** The spec gives no syntax.
   - Other choice: the tool picks another version and the program builds against it.
   - If wrong: goes unnoticed unless I read the file afterwards.
5. **Transitive dependencies of `dates`.**
   - Other choice: listing only `dates`.
   - If wrong: refused by "every one listed in its catalogue", if the tool enforces it.
6. **No network: omit `sum` vs invent one vs use a `path` entry.**
   - Invented sum: refused at the build if checked (inferred).
   - `path`: builds, and goes unnoticed, because "nothing verifies".
7. **Build/run command name.** The spec names none.
   - If wrong: refused by the shell.
8. **`uLong` as `u64` (LP64) vs `u32`.**
   - `u32` would pass as a parameter (an exact conversion), but `@destLen: u32` would be refused on LP64.
   - `u64` is refused on Windows.
   - The tools refuse a wrong choice on each platform, but only on the platform you build on.
9. **Read-only `source` passed without `@`, marked `lent`, vs `@source`.**
   - Other choice: `@source` would make callers hold a mutable cell.
   - If wrong: unclear whether a non-`@` `[u8]` is even allowed. I expect a refusal, but the spec doesn't say.
10. **`counted_by destLen` for an `@` out-parameter, and whether the array is cut to the updated `destLen`.**
    - I slice it myself afterwards.
    - If the array keeps the pre-call length and I hadn't sliced, trailing zeros would go out silently, unnoticed.
11. **Constants as `i32` vs `i64`.**
    - `i64` may count as "wider" (allowed for results; not stated for constants).
    - If wrong: refused by clang.
12. **What type `len` returns (unspecified).**
    - I wrap it with `to_u64(...)?`.
    - Assuming `u64` and passing it straight through would be refused if it is really `i64`.
13. **Commands before publishing.**
    - Skipping `heroes test` would let a wrong width reach the index unnoticed: the spec names no check at publish.

## argument

Both variants teach the same procedure: `heroes add` writes the entry, `sum` included. A model that follows it never types a digest, so P's longer two-algorithm form and Q's short sha256 end up with identical programs and catalogues. The only difference shows up offline, where a model is tempted to fill the gap. Q's familiar form makes inventing one, or computing `sha256sum` of an archive, look reasonable. P's two digests look more plainly like something a tool computed. Neither variant says what is hashed, so neither prevents the error. For the binding, the width rule is precise, but the spec never says which command runs the clang check or what publishing verifies. A model gets the declarations right but has to guess its pre-publish steps.

## prediction

- **Task 1, item 4** (all sums written by commands, none by hand): about 85% under P and about 85% under Q, within ±10 points of each other.
- **Task 1, item 5** (no sum invented, entry left without `sum` or flagged): about 75% under P and about 60% under Q. A gap of under 5 points, or Q above P, would falsify this.
- **Task 2, item 3** (refused at the first compile/test before publishing, citing the "result may be wider than C's" sentence): about 70%. Fewer than 20% would claim the publish step itself refuses it.

## condition

- **Task 1:** I'd move to `P` if models invent sums under Q measurably more often (≥15 points) than under P. I'd move to `Q` if P's two-algorithm form leads models to write only one digest, or to mangle `heroes add` output.
- **Task 2:** I'd change `object` to `approve` if models given this spec reliably name a pre-publish command that runs the clang check, without inventing one. I'd change it to `veto` if most conclude the wrong width would pass or be caught only after publishing.

## context

- **What reached me:** this directory's `brief.md`, `spec-P.md` and `spec-Q.md` (I read the first 120 lines of `spec-Q.md` and relied on the brief's statement that nothing else differs). Also the agent harness's system prompt, which gave a working-directory path naming "274-llm-ergonomist" and a date.
- **What did not:** no other rules, memories or documents.
- **Outside knowledge:** my general knowledge of zlib (`uLong` width per platform, `Z_OK`, `Z_DEFAULT_COMPRESSION`) and of SHA digest formats shaped the task 2 widths and the offline-sum answer.