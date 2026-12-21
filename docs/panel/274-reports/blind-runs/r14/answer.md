I couldn't save `report.md` because I have no tool that writes files. The brief says to give the whole report as the final answer in that case, so here it is.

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

**2. `heroes.toml`:** I don't write it by hand. I leave it to `heroes add dates`. After that command, I expect the file to read:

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
sum = "<whatever heroes add writes>"
```

The `json` and `kit` entries stay exactly as they are.

**3. Commands, in order:**
1. `heroes add dates`: fetches `dates` from the index and writes its `[dependencies.dates]` entry, including the exact version and the `sum`. The spec shows only `heroes add json`, with no version, so it doesn't say how to ask for 2.1.0. I would try `heroes add dates` and check that the version it writes is `2.1.0`. If it isn't, the spec gives me no supported way to pin it, which is a guess (see choice_points).
2. Build `report.hero`, for example `heroes build report.hero`. The spec names no build command, so this name is my guess. The build checks that `use <dates>/calendar` is in the catalogue, checks the sum, and compiles.
3. Run the program. It prints the row count, the JSON count, and the weekday, which I don't state because `dates` decides it.

I write no `test` or `doc` commands, because the task doesn't ask for them.

**4. Who wrote each `sum`:**
- `json` and `kit`: neither I nor any command of mine. They were already in the file and I left them untouched. Who wrote them isn't stated in my inputs (presumably `heroes add`).
- `dates`: the command `heroes add dates`. I write none of its characters.

**5. No network, writing the entry by hand:**

```
[dependencies.dates]
version = "2.1.0"
```

I write no `sum`. I can't compute one without the package's bytes, and inventing or copying one would be a lie the catalogue exists to catch.

At the next build, the package can't be fetched and the entry has no sum, so I expect the build to refuse and name the `dates` entry. The spec doesn't say whether a missing `sum` is refused, filled in, or fetched later, so that part is my inference.

The only way to build offline is a local copy of `dates`. With one, I'd write `path = "<dir>"` instead of `version`. Per the spec "nothing verifies" a path entry, so that build would succeed unverified. A `sum` would only appear once I run `heroes add dates` again with a network.

## verdict

**object**

## choice_points

1. **Named arguments for `weekday`.** The spec decided: the three `i64` parameters share a type, so names are mandatory. Leaving them out is refused by the compiler.
2. **`use <dates>/calendar` versus `use dates/calendar`.** The spec decided. Without the angle brackets the compiler looks for a local `dates/calendar.hero`, which doesn't exist, so the mistake is refused.
3. **Handling the `str?`.** I chose `.must()`, matching the file's style. `print` won't take a `T?` and `_` can't drop one, so I had to handle it somehow. A `match` would print the error code instead of aborting. `.default("")` would print an empty line, which goes on unnoticed.
4. **Order of the `use` lines.** Free to choose; any order is accepted.
5. **`heroes add dates` versus `heroes add dates/calendar`.** The `x/y` form is for an entry that publishes several packages. `calendar` is a module, not a package. The `<kit>/csv` example, where `csv` is both a package and the bound module, muddies this distinction. If the wrong form writes `packages = ["calendar"]`, the tool would probably refuse it, but the spec doesn't say.
6. **Pinning version 2.1.0.** The spec gives no syntax for this. If `heroes add` picks the latest version and that isn't 2.1.0, the build succeeds against the wrong version and nothing notices. Hand-editing the version afterwards would most likely fail the sum check, which the spec also doesn't state.
7. **Build command name.** Not named in the spec; I guessed. A wrong name is refused harmlessly.
8. **Writing `heroes.toml` by hand versus using a command.** The spec says `heroes add` writes the entry, so I used the command. A hand-written sum would be refused at verification if it's wrong.
9. **Offline: omit the sum, invent one, or use `path`.** I omitted it. An invented sum would presumably be refused at verification. A `path` entry is accepted and, per the spec, goes unverified. The spec doesn't say how a missing sum is treated.
10. **An inconsistency I noticed.** The spec's example gives `json` 1.4.2 a different sum from the task's `json` 1.4.2. Either what the sum covers isn't defined, or one of the two is wrong. A model that copies sums from the spec would not be caught until verification.

## argument

The language half of the task is fully decided by the spec: the bracketed `use`, mandatory named arguments, and handling the `T?` all either compile or are refused. The catalogue half is left to guessing. The spec names `heroes add` but not how to pin a version. It names no build command. It doesn't say what a missing or wrong `sum` does at build time, or what a sum hashes over; its own `json` 1.4.2 sum differs from the task's. It also blurs "package" and "module" in `<kit>/csv`. Nothing pushes a model toward fabricating a sum, so the spec doesn't mislead, but the version pin and the offline behaviour are guesses. That makes the verdict object, not approve.

## prediction

Of models given these same files:
- At least 85% will write `report.hero` equivalent to mine (bracketed `use`, named arguments, the `T?` handled).
- At least 75% will leave `heroes.toml` to `heroes add`.
- Fewer than 50% will agree on one exact command for pinning 2.1.0.
- At least 70% will refuse to fabricate a `sum` offline.
- At least 20% will write some sum-like string, or copy one, in item 5.

## condition

I'd move to approve if running the tools shows all three of these:
- `heroes add dates` writes 2.1.0 unprompted, or an obvious documented version syntax is accepted.
- A missing or invented sum is refused at build time, with a message naming the entry.
- `heroes add dates/calendar` is refused.

I'd move to veto if any of these turns out true:
- A hand-invented sum builds silently.
- A version hand-edited without a new sum builds silently.
- `heroes add` silently pins a version other than the one asked for.

## context

Nothing beyond `brief.md`, `spec.md` and `task.md` informed the work. The only other material was the system framing for this session: the working directory and date, and that I'm a Claude agent with a file-reading tool. No other instruction, rule, contract, memory or document reached my context.