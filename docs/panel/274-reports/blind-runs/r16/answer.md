I only have a Read tool, so I couldn't create `report.md`. As the brief allows, the whole report is below.

---

# report.md

## answer

**1. `report.hero`, whole:**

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

- **The `use` line:** `use <dates>/calendar` binds `calendar` (§1). The name doesn't clash with anything already bound or with a built-in.
- **Named arguments:** they are required here because all three parameters share the type `i64` (§9). The literals take `i64` from that context (§2).
- **`.must()`:** `print` accepts only a number, `str` or `bool` (§11), so the `str?` has to be unwrapped. `.must()` follows the file's own style. `main` has no `->`, so `?` isn't available.

**2. `heroes.toml`:** I leave this to a command: `heroes add dates`. When it's done, it should read:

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
sum = "<written by heroes add>"
```

I don't type the `dates` table myself. The `sum` placeholder above stands for whatever the command writes.

**3. Commands, in order:**
1. `heroes add dates`: writes the `[dependencies.dates]` entry (exact version and `sum`) into `heroes.toml` (§1). The spec gives no way to ask for version 2.1.0 (see choice points). So I then read the entry and check that it says `version = "2.1.0"`. If it doesn't, the spec gives me no legitimate fix, and I would stop.
2. I edit `report.hero` as in item 1. This is an edit, not a command.
3. I build `report.hero` to check that the `use` resolves against the catalogue and that the program type-checks. **The spec names no build command.** `heroes build report.hero` is my guess.
4. I run the binary, which should print a row count, a document count and the weekday. 21 December 2026 is a Monday, but the text the package returns isn't specified.

**4. Who wrote each `sum`:**
- `json` and `kit`: already in the catalogue. Neither I nor any command of mine wrote them; the earlier `heroes add` runs presumably did.
- `dates`: written by `heroes add dates`. I wrote no `sum` character by character.

**5. No network, writing by hand:**
- **What I write:** I can't produce a real `sum` without the package's bytes, and I won't make one up. If a copy of dates 2.1.0 is already on the machine, I write `[dependencies.dates]` with `path = "<that directory>"`. The spec allows this ("a local `path` alone, which nothing verifies"), but the entry is then unverified, and I would replace it with `heroes add dates` once the network is back. If there's no local copy, I write `[dependencies.dates]` with `version = "2.1.0"` and no `sum`.
- **What happens at the next build:** the spec doesn't say. It doesn't say whether a build fetches packages, whether there's a cache, or what a missing or wrong `sum` does. My expectation, not the text's: the build is refused, either because it can't fetch `dates` or because the entry lacks the `sum` an index entry must carry. With the `path` entry it builds, unverified.

## verdict

**object**

## choice_points

1. **How the catalogue entry gets written: command or by hand.**
   - The spec says "`heroes add json` writes that entry". I used the command.
   - Writing it by hand would need a `sum` I can't compute; a fabricated one is presumably refused at verification. The spec implies the sum is verified ("nothing verifies" a `path`) but doesn't say when, so this is only probably refused.
2. **Pinning version 2.1.0.**
   - The spec shows no version syntax for `heroes add`. I ran it bare and planned to check the result.
   - Another model may guess `heroes add dates@2.1.0`, `dates 2.1.0` or `--version`. The tool would refuse unknown syntax, but a bare add that resolves to a different version would go unnoticed unless someone checks.
3. **Whether `dates` publishes several packages and needs a `packages` key.**
   - The task calls `dates` "the package", so I treated it as a single-package entry.
   - If it were a multi-package entry, a missing `packages` key would be refused at the `use` (§1).
4. **Named arguments.** The spec decides: they are required when parameters share a type. Positional arguments are refused.
5. **Unwrapping the `str?`.**
   - I used `.must()`, matching the file. `.default("?")` or a `match` would also be legal.
   - Leaving it unwrapped is refused, because `print` takes only number, `str` or `bool`.
   - `.default` would silently print a fallback where `.must()` aborts. That difference goes unnoticed by the tools.
6. **Where the new `use` goes.** The spec has no ordering rule, so this changes nothing.
7. **The build command.**
   - The spec doesn't name one. I guessed `heroes build`.
   - A wrong guess is refused by the CLI.
8. **The offline entry.** Nothing in the spec decides this.
   - I chose `version` with no `sum`, or `path` if a copy exists.
   - A fabricated `sum` would presumably be refused later.
   - A `path` entry goes on unnoticed and unverified.
9. **An observation, not a choice.** The spec's example lists `json` 1.4.2 and `kit` 0.1.0 with sums different from the task's catalogue. I read the spec's sums as illustrative and left the task's untouched. If they were meant as real, either the catalogue or the example is wrong, and the spec doesn't say which.

## argument

The language rules in the spec decided all of item 1: path `use`, named arguments for parameters that share a type, unwrapping `T?` before `print`. They also decided the main line of item 2: `heroes add` writes the entry. But the spec shows no way to pin a version with `heroes add`, names no build command, and says nothing about when or how a `sum` is checked, or what a build does without network. Item 5 is therefore my guess, as is item 3's version check. A model given these files gets the code right but must invent part of the workflow.

## prediction

For models given these same files:
- **Item 1:** at least 85% write it as I did, with `use <dates>/calendar`, named arguments and an unwrap.
- **Item 2:** at least 75% leave the catalogue to `heroes add`. Under 50% use the same pinning form as each other.
- **Item 4:** at least 75% attribute the `dates` sum to the command.
- **Item 5:** under 40% give my answer: no fabricated sum, `version` only or `path`, and the outcome stated as unspecified. At least 25% hand-write a placeholder or invented `sum`.

## condition

Either of these would move me to **approve**: the item-5 and pinning answers above reach at least 80% agreement among models, or the spec gains text on `heroes add <pkg>@<version>`, the build command, and the build's behaviour with a missing or unverifiable `sum` offline. Either of these would move me to **veto**: at least 30% of models hand-write a `sum` and believe it valid, or the tools accept a fabricated `sum` without complaint.

## context

Only `brief.md`, `spec.md` and `task.md` reached my context, along with the harness's system prompt. That prompt says I'm a Claude agent and gives the working directory and date. No other instruction, rule, contract, memory or document reached my context.