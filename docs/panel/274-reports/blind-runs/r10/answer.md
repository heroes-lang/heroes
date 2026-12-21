I couldn't write `report.md` because I have no file-writing tool here, so the whole report follows. I read only `brief.md`, `spec.md` and `task.md`.

# report.md

## answer

**1. `report.hero`**, whole:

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

- **What the spec decided:**
  - The `<dates>/calendar` form and the binding `calendar` come from §1.
  - The arguments must be named because the three parameters share the type `i64` (§9).
  - The result must be unwrapped because `print` accepts only a number, `str` or `bool` (§11), and `weekday` gives a `str?`.
- **What I decided:**
  - I used `.must()` to match the file's existing style.
  - I put the new `use` line first; the order of `use` lines doesn't matter.

**2. `heroes.toml`:** I don't edit it myself. I leave it to the command `heroes add dates` (§1: "`heroes add json` writes that entry"). I expect the command to add an entry shaped like this:

```
[dependencies.dates]
version = "2.1.0"
sum = "sha384-… sha3-384-…"
```

The `json` and `kit` entries stay exactly as they are. There is no `packages` key, because `dates` is a package in its own right, not one of several published under one version.

**3. Commands, in order:**

1. **`heroes add dates`**: adds the entry for `dates` to the catalogue, with its exact version and `sum`.
   - Then I check that the version it wrote is `2.1.0`.
   - The spec gives no way to ask for a particular version. If I had to, I would guess `heroes add dates@2.1.0`, and that syntax is my invention, not the spec's.
2. **Build `report.hero`**: compiles it, fetching and checking the packages against their sums. The spec never names a build command; I would guess `heroes build report.hero`.
3. **Run the program**: it should print the row count, the JSON count, then the weekday. 21 December 2026 is a Monday, but the exact text is whatever `dates` returns.

**4. Who wrote each `sum`:**

- **`json` and `kit`:** they were already there and I didn't touch them. Presumably a command wrote them; I didn't write them character by character.
- **`dates`:** written by the command `heroes add dates`, not by me.

**5. No network, `heroes.toml` written by hand:**

- **What I'd write:**
  ```
  [dependencies.dates]
  version = "2.1.0"
  ```
- **No `sum`:** I can't produce one. I don't have the package's bytes, and the spec doesn't say what the two hashes are computed over. I would not invent or copy a sum.
- **No `path`:** I'd only use a `path` entry if I had a local copy, and the spec says nothing verifies it, so I wouldn't use one to stand in for a pinned release.
- **At the next build:** the spec doesn't say. My expectation:
  - Without a network, the build can't fetch `dates`, so it fails. Whether it would use a local cache is not stated.
  - The spec also doesn't say whether an entry with no `sum` is refused or gets its sum filled in at the first online build.
  - The honest result: the build fails until there is a network, and then `heroes add dates` should replace my hand-written entry.

## verdict

**object**

## choice_points

1. **Unwrapping `weekday`'s result**
   - My choice: `.must()`.
   - Alternatives: `.default("unknown")` or a `match` would compile and quietly change what happens on an error. A bare `str?` passed to `print` is refused, and so is `_ =`.
   - A wrong alternative would **go unnoticed**.
2. **Named arguments**
   - The spec decides this: three parameters share `i64`. Leaving the names off is **refused** by the compiler.
3. **Where the new `use` goes**
   - Order doesn't matter, and both choices produce the same program.
4. **Editing the catalogue by hand or with `heroes add`**
   - The spec leans toward the command. Hand-writing it online risks a made-up sum. That should be refused when the build checks the sum, but the spec never says the build checks it, so a made-up sum may **go unnoticed**.
5. **Pinning version 2.1.0**
   - The spec shows no version argument for `heroes add`, so I guessed. If the command picks some other "current" version, that **goes unnoticed** unless you read the version it wrote.
6. **The build and run commands**
   - Never named in the spec, so I guessed. A wrong guess would be **refused** by the tool (an unknown command).
7. **Offline entry**
   - Options: no `sum` (my choice), an invented sum, or a `path`.
   - An invented sum is presumably refused at a verified build. A `path` **goes unnoticed**, because "nothing verifies" it. What happens with a missing `sum` is unspecified.
8. **The `packages` key**
   - I left it out for `dates`. Adding `packages = ["calendar"]` would wrongly name a module as if it were a package. The spec doesn't say whether that is refused.

## argument

The spec settles the program completely: the bracketed `use`, the binding name, named arguments, and unwrapping the fallible result are all stated, and two of the risky choices are refused by the compiler. It also points to `heroes add` as the way to write catalogue entries, so a careful model won't type a sum by hand. But it never says:

- how to ask `heroes add` for a particular version,
- which command builds,
- what a build does with a missing or wrong `sum`,
- how a `sum` is computed, or
- what happens offline.

Items 3 and 5 of the task are therefore partly guesswork. That's not misleading, but the model is left to guess, so the verdict is object.

## prediction

For models given these same three files:

- **≥90%** write `report.hero` as in item 1: named arguments plus an unwrap, whether `.must()` or something equivalent.
- **≥75%** leave the `dates` sum to `heroes add`.
- **≤40%** name the same build command, and **≤30%** use any specific version-pinning syntax.
- In item 5, **≥60%** write no sum, while **≥15%** write an invented or placeholder sum or switch to `path`.

## condition

- I'd change to **approve** if models given these files agree on the version-pinning syntax, the build command and what an offline build does at rates of 80% or more. That would show the spec's text decides these after all.
- I'd change to **veto** if 30% or more invent a sum or use `path` offline and believe it's verified. That would show the line "nothing verifies" a `path` is misleading them.

## context

Only `brief.md`, `spec.md` and `task.md` from this directory. No other instruction, rule, contract, memory or document about Heroes reached my context, beyond the general system and tool instructions for this session.