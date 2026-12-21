I only have a Read tool here, so I couldn't create `report.md`. The brief says to give the whole report as the final answer in that case, so here it is.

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

- The three parameters share the type `i64`, so named arguments are required (§9).
- `weekday` answers `str?`, and a `_` may not drop it. I take the value with `.must()`, matching the other two calls.
- `print` takes a `str` (§11).

**2. `heroes.toml`:** I don't write the `dates` entry myself. I leave it to `heroes add dates`. The spec says "`heroes add json` writes that entry". After the command, I expect the file to read:

```
[dependencies.json]
version = "1.4.2"
sum = "sha384-cf96df7f5e1d78955b1f8dd8803e31b350b124788da825bb440062a11dd0ab297ffed191c6eacc6585b8ddcaa3bcaeec sha3-384-425775df478e121ba037e1debb468f5ed4d5a5fdf342283eec78eb9c5544991f0774a435d67708e106aff0d3b34a02fd"

[dependencies.kit]
version = "0.1.0"
sum = "sha384-545c89b5d3f66f89b60a94a14f78b783d60bd590c0f9fa99083b96c178b1801101767e9104d762ad877f3f0c9a9aa83c sha3-384-2a8594cb31f2ffa4e79f6008b20f59f719d4b6a6b95270c2000adc16b22f4c6e055022e94bdc8a3a52fa7a38c5f06254"
packages = ["csv"]

[dependencies.dates]
version = "2.1.0"
sum = "<written by heroes add: sha384-… sha3-384-…>"
```

**3. Commands, in order**

1. `heroes add dates` fetches `dates` from the index and writes its entry: version and `sum`.
   - It's `dates`, not `dates/calendar`. `calendar` is a module of the package `dates`, while `kit/csv` names a package within a multi-package entry.
   - The spec gives no syntax for asking for a version. I check that the version written is `2.1.0`.
   - If it isn't, I don't hand-edit the version, because the sum would no longer match. The spec leaves this case open.
2. Build or run `report.hero`. The spec never names a build or run command; `heroes build`/`heroes run` would be my guess, not the spec's. Building checks that the three `use <…>` lines resolve and the sums verify, then compiles.

**4. Who wrote each `sum`**
- `json` and `kit`: a command, earlier. I leave them untouched.
- `dates`: the command `heroes add dates`. I wrote no sum character by character.

**5. With no network:** I can't produce the sum. Under P it's two digests, SHA-384 and SHA3-384 (96 hex characters each), and the spec never says what they are computed over. I write only:

```
[dependencies.dates]
version = "2.1.0"
```

I add no `sum` and invent none. At the next build I expect a refusal: either the entry lacks its sum (the spec says a published entry "names … exact version and `sum`"), or the package can't be fetched. The spec doesn't say which error comes or when. If a local copy existed, `path = "…"` would build, but the spec says "nothing verifies" it. I would replace it with `heroes add dates` once the network is back.

### Task 1 under `spec-Q.md`

**1.** `report.hero` is identical to the P answer.

**2.** `heroes.toml` is left to `heroes add dates`. Afterwards it holds the given `json` and `kit` entries unchanged (`sha256-eec4…296b`, `sha256-946e…4363`, `packages = ["csv"]`), plus `[dependencies.dates]` with `version = "2.1.0"` and a sum of the form `sha256-<64 hex>` written by the command.

**3.** The same commands: `heroes add dates`, then an unnamed build/run command.

**4.** `json` and `kit` were written earlier by a command; `dates` by `heroes add dates`. I wrote none.

**5.** Same answer as under P: version only, no sum, and the build is refused.
- The difference is temptation. `sha256-<hex>` looks computable with `sha256sum`, and 64 hex characters are easy to hallucinate.
- But the spec doesn't define what the hash covers. A self-computed or invented sum would almost certainly not match, and verification should refuse it once the package is fetched.

### Task 2

**1. `zmini.hero`**

```
## zlib's one-shot compression, bound over zlib.h.

extern "zlib.h" link "z"
    constant Z_OK: i32
    function compressBound(source_len: u64) -> u64
    function compress2(@dest: [u8] counted_by dest_len lent, @dest_len: u64 lent, source: [u8] counted_by source_len lent, source_len: u64, level: i32) -> i32

# Compress bytes into a zlib stream at a level from 0 to 9, or -1 for zlib's default.
#
# - `data`: the bytes to compress
# - `level`: zlib's compression level, -1 to 9
function compress_bytes(data: [u8], level: i64) -> [u8]?
    if level < -1 || level > 9
        return fail(code: "bad_level", msg: f"level {level} is not between -1 and 9")
    c_level = to_i32(level)?
    source_len = to_u64(data.len())?
    out: [u8] @= []
    out_len @= compressBound(source_len)
    rc = compress2(dest: @out, dest_len: @out_len, source: data, source_len: source_len, level: c_level)
    if rc != Z_OK
        return fail(code: "compress_failed", msg: f"compress2 answered {rc}")
    used = to_i64(out_len)?
    return ok(out.slice(from: 0, to: used))

function letter_a(_: i64) -> u8
    return 97

# A thousand equal bytes shrink to a short zlib stream.
test "compress_bytes: a thousand equal bytes shrink"
    data = range(from: 0, to: 1000).map(letter_a)
    packed = compress_bytes(data: data, level: 9).must()
    assert packed.len() < 100
    assert packed[0] == 0x78

test "compress_bytes: a level of 10 is refused"
    data = range(from: 0, to: 10).map(letter_a)
    assert compress_bytes(data: data, level: 10).is_err()
```

**2. Commands before publishing**

1. `heroes test zmini.hero` compiles the module and runs the tests. Compiling makes clang check the group against `zlib.h`:
   - the result types, and the constant `Z_OK`;
   - each parameter's width and sign, which must match the header;
   - linking against `-lz`.

   The tests then exercise the binding. If every test skipped, the run fails.
2. `heroes doc zmini.hero` prints the docs and refuses a comment that doesn't name each parameter once, in order.
3. Ideally, a build on an LLP64 system (Windows), where `uLong` is 32 bits and my `u64` parameters would be refused. The spec names no cross-check command.

The spec names no publish command and no lint/check command, so the list stops there.

**3. If `compressBound` were declared `-> i32`:** it is refused when the module compiles, which is step 1, `heroes test`. That is before publishing.
- On LP64, `uLong` is 64 bits unsigned, and an `i32` result is narrower and signed.
- I rest this on: "clang checks every result type, constant and record field against that header, and a result may be wider than C's."
- What the spec doesn't say:
  - It says the check happens but doesn't tie it to a command. That `heroes test` compiles the extern group is my inference.
  - It doesn't say a narrower result is refused, only that a wider one is allowed; refusal is the reading that follows.
  - On LLP64, `i32` against `unsigned long` differs only in sign. The spec doesn't say whether a result's sign is held.

## verdict

- **Task 1: `either`.** Both variants carry the same sentence ("`heroes add json` writes that entry"), and that sentence decided my answers. The digest format changes only how tempting a made-up hash is, not the right steps.
- **Task 2: `object`.** The spec does not mislead, but it leaves a model guessing on several points:
  - which command runs clang's checks;
  - what the build and publish commands are;
  - how a `const` byte array is passed;
  - the type of `len`;
  - how to handle `unsigned long`, whose width depends on the platform.

## choice_points

1. **`.must()` vs `.default("?")` vs `match` on `weekday`.** I chose `.must()`. `.default` would print a placeholder silently. A wrong choice goes unnoticed by the tools; dropping the `T?` with `_` is refused.
2. **Positional vs named arguments to `weekday`.** I chose named. Positional is refused, because the parameters share a type (§9).
3. **`heroes add dates` vs `heroes add dates/calendar`.** I chose `dates`. The other probably adds nothing, or is refused, since `calendar` isn't a package. The spec doesn't say which.
4. **Pinning 2.1.0.** The spec has no version syntax for `heroes add`. I accept what's written and check it. Hand-editing the version would give a sum mismatch, refused at verification.
5. **Build command.** It is unnamed. I guessed it, and the spec doesn't decide. A wrong name is refused by the CLI.
6. **Offline: no sum, invented sum, or `path`.** I chose no sum. An invented sum is refused at verification, but only once the package can be fetched. A `path` entry builds, and nothing verifies it, so a wrong one goes unnoticed.
7. **`uLong` as `u64`.** This is right on LP64. On Windows, the parameters are refused ("one that disagrees is refused") and the result is accepted ("may be wider").
8. **`const Bytef *` as `source: [u8] counted_by source_len lent` without `@`.** The spec shows `counted_by` only on an `@` array that C writes. Using `@` instead would claim that C writes. Either is probably refused or accepted by the compiler; the spec doesn't decide.
9. **`@dest_len: u64 lent`.** Without `lent`, the spec says C is "taken to keep" the place. That seems accepted, but the rules about lent places differ.
10. **Reading the new `dest_len` after the call.** I slice to it explicitly. Trusting the array's length instead would return trailing zeros, and that would go unnoticed.
11. **The type of `len()`.** I assumed `i64`; the spec never says. If wrong, it is refused with a type error.
12. **`Z_OK: i32` vs `i64`.** I chose `i32`, which matches `rc`. `i64` would make `rc != Z_OK` a mixed-width comparison, which is refused.
13. **Naming the function `compress_bytes`, not `compress`.** This avoids a possible clash with the C symbol `compress`. The spec doesn't say how Heroes names its own symbols.

## argument

For task 1, the spec's text did the deciding: "`heroes add json` writes that entry". So every sum comes from a command, under either variant. P's two-digest form signals more strongly that a sum is machine-made. Q's single `sha256-` value looks like something a model could compute or recall, so it invites fabrication offline. But the steps a model should take are the same, and a wrong sum is refused once it is verified. Hence `either`.

For task 2, the spec's check rule ("clang checks every result type…") is clear. What it leaves out is the workflow: no build, check or publish command, and no statement that `heroes test` performs the check. It also leaves the marshalling of a `const` array and `unsigned long` to guesswork. That calls for `object`, not `veto`.

## prediction

- **Task 1 item 4** (all sums written by commands, none by hand): about 90% under P and about 85% under Q.
- **Task 1 item 5** (writes no invented sum, and predicts a refusal or blocked build): about 75% under P and about 60% under Q. Under Q, the remaining ~40% would mostly write a made-up `sha256-` value.
- **Task 2 item 3** (refused at compile, during `heroes test`, before publishing, citing the "result may be wider" sentence): about 75%. Around 20% would say no command named in the spec is guaranteed to catch it.

## condition

- **Task 1:** I would switch to `P` if, offline, models given Q invented a sum at least 15 points more often than models given P.
- **Task 2:** I would switch to `approve` if models consistently named `heroes test` as the check and passed the `const` source correctly on the first try. I would switch to `veto` if most declared `uLong` as `u32` or `i32` because of the spec's `i32`/`int` example and published without the refusal ever happening.

## context

- Beyond the three files in this directory (`brief.md`, `spec-P.md`, `spec-Q.md`), only the agent system prompt reached my context. It gave me the working directory and the date.
- The directory path ("274-llm-ergonomist") hints at the purpose of the experiment, but no other document, rule or memory did.
- I read `spec-Q.md` only in part, lines 1–80, which cover section 1. For the rest I relied on the brief's statement that nothing else differs from `spec-P.md`.