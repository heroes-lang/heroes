I could only read files in this session, so I couldn't write `report.md`. As the brief allows, here is the whole report.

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

**2. `heroes.toml`:** I don't write it by hand. I leave it to `heroes add dates`, run with the version pinned to 2.1.0. When the command is done the file should read as below. The `dates` sum is whatever the command writes; I can't produce it myself.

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

If `dates` needs packages of its own, the spec says the program's catalogue must list every one of them ("a program holds one version of each package, every one listed in its catalogue"). I expect `heroes add` to write those entries too, but the spec doesn't say so.

**3. Commands, in order:**
1. `heroes add dates`, with version 2.1.0. This fetches `dates` from the index and writes its `[dependencies.dates]` entry: version and `sum`. The spec doesn't give a way to pin the version, so `dates@2.1.0` or `--version 2.1.0` would be a guess. Plain `heroes add dates` presumably takes whatever version the index offers, so I would check that the entry says `"2.1.0"`.
2. Build and run `report.hero`. The spec names no build command (`heroes build` or `heroes run` would be a guess). This should compile the program, fetch the three packages and check them against their sums, then print two counts and the weekday. 21 December 2026 is a Monday; the exact text depends on what `dates` returns.

**4. Who wrote each `sum`:**
- `json`: not me. It was already there, presumably written by `heroes add json`, and I didn't touch it.
- `kit`: not me. It was already there, presumably written by `heroes add kit/csv`, and I didn't touch it.
- `dates`: the command `heroes add dates`. I typed no character of it.

**5. Offline, writing `heroes.toml` by hand:**
- I write `[dependencies.dates]` with `version = "2.1.0"` and **no `sum`**. I won't make one up. With no network I don't have the package, and even with it the spec doesn't say which bytes the two hashes cover, so I couldn't compute it by hand.
- I wouldn't use `path = ...` as a stand-in. The task asks for the published package, and a `path` entry is one "which nothing verifies".
- At the next build, the spec doesn't say what happens. My best guess is that the build is refused, because `dates` can't be fetched and has no sum to check against. Once there is network, `heroes add dates` should write the sum.
- An invented sum would most likely be caught when the package is first fetched and checked, since the spec implies index entries are verified. But that is an inference, not something the spec states.

## verdict

**object**

## choice_points

1. **How to handle the `str?` from `weekday`.**
   - My choice: `.must()`, the same as the existing lines.
   - `?` would be refused, because `main` doesn't return a fallible type.
   - `_ =` would be refused.
   - Passing the `str?` straight to `print` would be refused, since `print` takes only numbers, `str` and `bool`.
   - `.default("")` or a `match` would be accepted but behave differently: `.default("")` would quietly print an empty line if `weekday` failed, and nothing would flag it.
2. **Named arguments.** The spec decided this. All three parameters are `i64`, so labels are required, and a call without them is refused. The label order follows the signature; the spec says the other order is another type, so swapping them is presumably refused.
3. **Where the new `use` and `print` go.**
   - My choice: the `use` after the others, the `print` last.
   - The `use` position has no effect, because declaration order doesn't matter.
   - Printing the weekday earlier would change the output order. Nothing would catch that.
4. **No alias on the `use`.** `calendar` doesn't clash with anything, so no `as` was needed. A clash would have been refused.
5. **Command or hand edit for the online case.** The spec decided this: `heroes add` writes the entry. A hand-written sum might be refused when fetched (inferred, not stated).
6. **How to pin the version with `heroes add`.** Not specified. A wrong form might be refused by the command, or it might quietly pick a different version. That would go unnoticed unless someone reads the version in the file.
7. **Build command.** Not named anywhere in the spec. A wrong name would be refused by the tool, so it's a guess but a harmless one.
8. **Packages that `dates` depends on.** The spec requires the catalogue to list them. Whether `heroes add` writes them is not said, and neither is whether a missing one is refused at build.
9. **Offline entry.**
   - My choice: version with no sum.
   - An invented sum might be refused on fetch (inferred).
   - A `path` entry would be accepted with nothing checked, so the switch would go unnoticed.
   - What a build does with a missing sum is not specified.

## argument

The code is fully determined by the spec. Required labels, `.must()`, and `print` accepting only `str` leave one correct line, and most wrong versions are refused by the compiler. The tooling is a different story. The spec names `heroes add` but doesn't say how to pin a version, doesn't name the build command, and doesn't say what a build does with an entry that has no sum or a wrong one, or with packages that `dates` itself needs. It also doesn't define which bytes a `sum` hashes, so a model working offline can only decline to write one; it can't follow a stated rule. Nothing in the text points the wrong way, so this is not a veto. But a model has to guess at items 3 and 5, which is why I object.

## prediction

For models given these same files:
- At least 90% write the same `report.hero` line: labelled arguments and `.must()`.
- At least 85% leave `heroes.toml` to `heroes add dates`.
- At most 50% use the same version-pinning syntax and the same build command name as each other.
- At least 70% refuse to invent a `sum` offline.
- At most 40% give the same prediction of what the offline build does.

## condition

I would move to **approve** if any of these turned out true:
- Running the real tools shows that plain `heroes add dates` deterministically writes 2.1.0, adds any packages `dates` depends on, and that the build command is the one most models guess.
- A build with an entry that has no sum gives a clear refusal naming `heroes add`.

I would move to **veto** if models given these files often invent a sum or switch to a `path` entry offline and the tools accept it without complaint.

## context

Only `brief.md`, `spec.md` and `task.md` from this directory reached my context, plus the system and harness instructions for this session: the working directory, the date, and the available tool. No other project file, rule, contract or memory was read or supplied.