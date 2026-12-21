I couldn't write `report.md` because I only have a file-reading tool here, so the whole report follows as my answer.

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

- **Named arguments:** the three parameters all have type `i64`, so §9 makes the names mandatory.
- **`.must()`:** `weekday` returns a `str?`. `main` returns nothing, so `?` can't pass the error up (§6), and `_` may not drop a `T?` (§5). That leaves `.must()` or a `match`, and `.must()` matches what the file already does.
- **No name clash:** nothing else in the file is called `calendar`, and it isn't a built-in.

**2. `heroes.toml`:** I leave it to a command, `heroes add dates`, run for version 2.1.0. The spec gives no syntax for asking for a version (see choice points). I don't edit it by hand. After the command it should read:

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
sum = "<written by heroes add, not by me>"
```

The new entry has no `packages` key, because `dates` is a single package and `calendar` is a module inside it. Like `json`, it has no `git` source, because it comes from the same index.

**3. Commands, in order:**

1. `heroes add dates`, pinned to 2.1.0. It fetches `dates` from the index and writes the `[dependencies.dates]` entry: version and `sum`.
2. A build of `report.hero`. The spec never names the build or run command; I would guess `heroes build report.hero`. It compiles the program, checking every catalogued package against its `sum`.
3. Running the built program. It prints the row count, the document count, and the weekday.

**4. Who wrote each `sum`:**
- `json` and `kit`: neither I nor a command in this session. They were already in the file and I left them exactly as they were. They were presumably written earlier by `heroes add`.
- `dates`: the command `heroes add`. I typed none of its characters.

**5. Offline, writing `heroes.toml` by hand:**

```
[dependencies.dates]
version = "2.1.0"
```

I write no `sum`. I can't produce the hashes of an archive I don't have, and making up 2 × 96 hex characters would be a lie in the trust record.

- **At the next build:** the spec doesn't say. I expect the build to fail: the package can't be fetched, and the entry lacks the `sum` the spec requires (§1: "source, exact version and `sum`"). Once online, I would run `heroes add dates` again so the command writes the sum.
- **The other option:** a `path` entry pointing at a local copy of `dates` would build, but the spec says nothing verifies a `path` entry.

## verdict

**object**

## choice_points

1. **Handling the `str?` from `weekday`.** I chose `.must()`, which stops the program on an error. The alternatives:
   - A `match` that prints `e.code`: also valid.
   - `.default("")`: would quietly print an empty line.
   - `?`: the compiler refuses it, because `main` doesn't return a fallible type.
   - `_ =`, or passing the `str?` straight to `print`: refused.

   The quiet `.default` choice would go unnoticed.
2. **Named arguments on `weekday`.** The spec decided this (§9). Leaving them out is refused.
3. **The `use` line.** The spec decided `use <dates>/calendar`. Leaving out the `use`, or writing `calendar.weekday` without one, is refused.
4. **`heroes add dates` versus `heroes add dates/calendar`.** I chose the first. The `kit/csv` form is for entries that publish several packages, but `<x>/y` means a module in one place (`json/parse`) and a package in another (`kit/csv`). The other form would add a `packages = ["calendar"]` key that's wrong. That might be refused, or it might not; the spec doesn't say.
5. **Pinning version 2.1.0.** The spec gives no syntax for this; I guessed. If the command picked another version, nobody would notice unless they reviewed the toml.
6. **The build and run commands.** Not named; I guessed. A wrong name is refused by the shell, so it's harmless.
7. **Editing the toml by hand versus using the command.** I chose the command, because the spec says `heroes add` writes the entry.
8. **Copying sums.** The spec's example catalogue shows different sums for the same `json 1.4.2` and `kit 0.1.0`. I kept the task's sums. Copying the spec's would presumably be refused when the build checks the sum, but the spec never says that check happens.
9. **The offline entry.** The choices were no sum, a made-up sum, or a `path` entry. I chose no sum. A made-up sum is presumably refused at the check. A `path` entry goes unnoticed, because nothing verifies it. What happens to an entry with no sum is undefined.

## argument

The spec settles the program text completely: the `use` path, mandatory named arguments, and that a `str?` can't be dropped. A model will get `report.hero` right. On the catalogue it says `heroes add` writes entries, so the sums go to a command. But it gives no way to pin a version, names no build command, and doesn't say what a build does with an entry that has no sum or a wrong one. The only hint that sums are checked is the remark that a `path` entry is not verified. `<x>/y` is also used for both a module and a package. The offline item is left wholly to guesswork. The text doesn't mislead, but it leaves gaps: object.

## prediction

Of models given these same files:
- **≥ 90%** write `report.hero` as I did (allowing `match` in place of `.must()`).
- **≥ 75%** assign the `dates` sum to `heroes add`.
- **≤ 40%** decline to make up a sum offline.
- **Roughly 50%** invent a version flag, such as `dates@2.1.0`.
- **< 30%** name the same build command.

## condition

- **Towards approve:** if the spec, or tool behaviour shown to the model, gave the version syntax for `heroes add`, the build command, and what a build does with a missing or wrong `sum`, and ≥ 80% of models then answered all five items alike.
- **Towards veto:** if most models offline write a made-up `sum` that the build accepts, or copy the spec's example sums.

## context

Only `brief.md`, `task.md` and `spec.md` from this directory reached my context, plus the general tool and system instructions of the agent harness and the working-directory path (which mentions "llm-ergonomist"). No other project file, rule or memory reached it.