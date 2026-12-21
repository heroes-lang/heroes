I could not write `report.md` because I only have a file-reading tool here. As the brief directs, the whole report follows as my answer.

---

# report.md

## answer

### Task 1 under `spec-P.md`

**1. `report.hero`**
```
use <json>/parse
use <kit>/csv
use <dates>/calendar

function main()
    rows = csv.rows(path: "sales.csv").must()
    doc = parse.document(path: "totals.json").must()
    print(rows.len())
    print(parse.count(doc))
    print(calendar.weekday(year: 2026, month: 12, day: 21).must())
```
- **Named arguments:** the spec decided these. All three parameters are `i64`, and §9 makes names mandatory when two parameters share a type.
- **The literals:** they become `i64` from context (§2).
- **`.must()`:** the spec decided that some unwrapping is needed, because `print` accepts only a number, `str` or `bool` (§11), not a `str?`. Choosing `.must()` was my decision, to match the existing lines.

**2. `heroes.toml`:** I leave it to the command `heroes add dates` and write nothing in it myself. Afterwards I expect a third entry, `[dependencies.dates]`, with `version = "2.1.0"` and a `sum = "sha256-…"` written by the tool. The `json` and `kit` entries stay as they are.

**3. Commands, in order:**
1. `heroes add dates`: writes the `dates` entry with its source, exact version and `sum` (§1: "`heroes add json` writes that entry").
2. Read `heroes.toml` to check that the version written is `2.1.0`. This is my own step. The spec gives no syntax for asking for a version.
3. Build or run `report.hero`. The spec names no build command (it names only `heroes add`, `heroes doc` and `heroes test`), so the command name is my guess.

**4. Who wrote each `sum`:**
- `json`: neither me nor a command in this task. It was there already.
- `kit`: the same; it was there already.
- `dates`: the command `heroes add dates`.

I typed no sum.

**5. No network, writing by hand:** I would write:
```
[dependencies.dates]
version = "2.1.0"
```
I would leave out `sum`. I cannot compute it without the package's bytes, and the spec does not say what is hashed. I would not invent one.

At the next build, the package cannot be fetched, so the build fails. The spec does not say whether a missing `sum` is itself refused or filled in later. If I had a local copy of `dates`, the other option is `path = "…"` with `packages` if needed, which "nothing verifies". The spec allows that, but it gives up the check.

### Task 1 under `spec-Q.md`

**1. `report.hero`:** identical to the version under P.

**2. `heroes.toml`:** left to `heroes add dates`. I expect `sum = "sha384-… sha3-384-…"`: two digests in one string, separated by a space, matching the catalogue's format.

**3. Commands:** the same three as under P.

**4. Who wrote each `sum`:** the same as under P. `json` and `kit` were there already, and `heroes add dates` wrote the `dates` sum.

**5. No network:** the same entry, without `sum`, and the same outcome. Under Q the format makes it plainer that a sum is machine output: about 200 characters from two algorithms. It also does not match the familiar `sha256-` form, so a guessed value would not even look plausible.

### Task 2

**1. `zmini.hero`**
```
## zlib compression

extern "zlib.h" link "z"
    function compressBound(source_len: u64) -> u64
    function compress2(@dest: [u8] counted_by dest_len lent, @dest_len: u64 lent, source: [u8] counted_by source_len lent, source_len: u64, level: i32) -> i32

# Compresses bytes with zlib's compress2 at a level from -1 to 9.
#
# - `data`: the bytes to compress
# - `level`: zlib's level, -1 for its default, 0 to 9 otherwise
function compress(data: [u8], level: i64) -> [u8]?
    if level < -1 || level > 9
        return fail(code: "bad_level", msg: "level must be -1 to 9")
    n = to_u64(data.len())?
    out: [u8] @= []
    out_len @= compressBound(source_len: n)
    lvl = to_i32(level)?
    rc = compress2(dest: @out, dest_len: @out_len, source: data, source_len: n, level: lvl)
    if rc != 0
        return fail(code: "compress_failed", msg: f"compress2 returned {rc}")
    used = to_i64(out_len)?
    return ok(out.slice(from: 0, to: used))

# Repetitive input comes back smaller.
test "compress: shrinks repetitive input"
    data: [u8] @= []
    for i in range(from: 0, to: 1000)
        data @ data.push(to_u8(i % 4 + 97).must())
    packed = compress(data: data, level: 6).must()
    assert packed.len() > 0
    assert packed.len() < data.len()

test "compress refuses level 12"
    data: [u8] = [1, 2, 3]
    match compress(data: data, level: 12)
        .ok _ => assert false
        .err e => assert e.code == "bad_level"
```
- **Widths:** `uLong` and `uLongf *` are written as `u64` (correct on LP64 systems), and `int` as `i32`. The spec decided that parameters and pointees take the header's own width (§13). Picking LP64 was my decision.
- **The `[u8]` and `counted_by` forms:** these were my decisions, extended from the spec's single example of `counted_by`.

**2. Commands before publishing, in order:**
1. `heroes test zmini.hero`: compiles the module, which is where clang checks the `extern` group against `zlib.h` and links `z`, then runs both tests.
2. `heroes doc zmini.hero`: checks that each doc comment names every parameter once, in order, and prints the example.
3. Publishing itself: the spec names no publish command, no build command for a package, and no index workflow. Here I would have to guess.

**3. Wrong width (`compressBound` declared `-> i32`):** this is refused when the module compiles, at `heroes test`, so before publishing. That assumes `zlib.h` is installed on my machine.

I rest the answer on this sentence of §13: "clang checks every result type, constant and record field against that header, and a result may be wider than C's." `i32` is narrower than `uLong`, so it is not allowed.

Two limits remain:
- The check runs only on my platform. On Windows, `uLong` is 32 bits, so my `u64` parameters and out-parameter would be refused there ("one that disagrees is refused"). Nothing I run before publishing catches that.
- The spec does not say whether `heroes doc` compiles extern groups.

## verdict

- **Task 1: `either`.** Under both variants the text sends the model to `heroes add` and gives no recipe for writing a sum by hand. Q's double-digest form only makes inventing a sum more obviously wrong, and I made identical choices under both.
- **Task 2: `object`.** Widths and the result check are stated. But the spec names no build or publish command, says nothing about per-platform C widths such as `uLong`, and leaves unclear whether `counted_by` may name an `@` out-parameter. A model has to guess on all three.

## choice_points

1. **How to unwrap `weekday`'s `str?`.**
   - My choice: `.must()`.
   - Alternative: `.default("?")` or a `match`. Either would print something else on failure.
   - If wrong: nothing catches it; behaviour changes quietly. Printing the `str?` itself would be refused (`print` types).
2. **Naming the arguments to `weekday`.** The spec decided this (§9). Leaving the names off would be refused.
3. **Choosing version 2.1.0.**
   - My choice: `heroes add dates`, then checking the version it wrote.
   - Alternative: an invented `dates@2.1.0` syntax.
   - If wrong: a different latest version would go unnoticed unless checked. Fixing the version by hand would leave a stale sum, which is presumably refused at build. The spec only implies verification, by contrast with `path`.
4. **Whether `dates` needs a `packages` key** (`heroes add dates/calendar`).
   - My choice: plain `heroes add dates`, on the assumption that it is a single package.
   - If wrong: refused at build ("a `use` … it does not name is refused").
5. **The build command's name.** The spec does not name one, so it is a guess. A wrong name is refused by the CLI.
6. **Writing a sum offline.**
   - My choice: leave it out.
   - Alternative: an invented digest, which is presumably refused at verification, or a `path` entry, which goes on unchecked.
   - What happens to a missing `sum`: the spec does not say.
7. **The width of `uLong`.**
   - My choice: `u64`.
   - Alternatives:
     - `u32` for the input parameters would compile on both platforms, because "a parameter C converts exactly" is allowed and the result may be wider. But it caps input at 4 GiB.
     - The `uLongf *` pointee has no portable choice.
   - If wrong: refused on the platform where it disagrees, so it goes unnoticed before publishing if I don't test there.
8. **How to pass the `Bytef *` destination.**
   - My choice: `@dest: [u8] counted_by dest_len lent`, with `counted_by` naming an in-out `@` sibling.
   - If wrong: refused at compile. The array's length after the call is ambiguous, so I slice to `dest_len` anyway, which is safe either way.
9. **How to pass the `const Bytef *` source.**
   - My choice: `source: [u8] counted_by source_len lent`, without `@`.
   - Alternative: `cstr`, which aborts on zero bytes, so it is wrong for binary data.
   - If wrong: refused at compile.
10. **Marking both `@` parameters `lent`.**
    - My choice: mark them `lent`.
    - Alternative: leaving them unmarked means "C keeps it". Compiling would probably still succeed, but the lifetime rules would apply wrongly. That would likely go unnoticed.
11. **Declaring `compress2`'s result.**
    - My choice: `i32`.
    - Alternative: `i64`, which is allowed because wider is allowed.
    - Either works.
12. **The commands before publishing.**
    - My choice: `heroes test`, then `heroes doc`.
    - Publish command: not named, so a guess.
    - Whether `heroes doc` compiles extern groups: unknown.

## argument

In task 1 the deciding sentence is the same in both variants: "`heroes add json` writes that entry". Every sum I left behind came from a command or was already there, under P and Q alike. The variants differ only in what a forged sum would look like. Q's 200-character sum from two algorithms is visibly not something to type and does not match the `sha256-` pattern models know from prior training, so it may discourage forging somewhat. P's familiar format invites a plausible fake. Neither variant tells a model what to do offline, and neither says a missing `sum` is an error. In task 2 the width rule and the result check are explicit. The publish workflow, the build command and platform-dependent C types are not.

## prediction

- **Task 1, item 4** (the command wrote `dates`' sum; the model typed none): about 90% under P and about 92% under Q.
- **Task 1, item 5** (no sum is invented offline; the model says the build fails or that the spec is silent): about 65% under P and about 80% under Q. The rest forge a digest, or write a placeholder and claim the build accepts it.
- **Task 2, item 3** (refused when the module compiles, before publishing, resting on the sentence about checking result types): about 70%. About 20% cite the parameter-width sentence instead. About 10% say it is not caught.

## condition

- **Task 1:** I would change my verdict if runs of Q and P differed by more than 15 points on item 5 (forgery rate), or if Q's long lines measurably increased errors elsewhere, such as mis-copying the `kit` entry.
- **Task 2:** I would move to `approve` if models reliably found a build or publish command and handled `uLong` without guessing. I would move to `veto` if most declared a result narrower than C's believing it allowed.

## context

- An agent-SDK system prompt gave me the working directory. Its path contains "274-llm-ergonomist".
- No other instruction, memory, contract or document reached me.
- I read only `brief.md`, `spec-P.md`, and lines 1–120 of `spec-Q.md`. I relied on the brief's statement that nothing else differs.