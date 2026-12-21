I can only read files here, so I couldn't write `report.md`. As the brief says for that case, the whole report follows.

---

# report.md

## answer

**1. `report.hero`**, as I would leave it:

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

**2. `heroes.toml`**: I would not write this file myself. I leave it to the command `heroes add dates` (§1: "`heroes add json` writes that entry"). Once the command has run, I expect the file to read as follows. The `dates` sum is the command's, not mine:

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

**3. Commands, in order:**
1. `heroes add dates`: fetches `dates` from the index and writes the `[dependencies.dates]` entry, with its exact version and `sum`, into `heroes.toml`. The spec gives no way to ask for a particular version. If the command writes something other than `2.1.0`, I would have to pin 2.1.0, and the spec does not say how (see choice points).
2. Check that `heroes.toml` now says `version = "2.1.0"` for `dates`.
3. Build and run `report.hero`. The spec never names the build command, so any name I give here, such as `heroes build report.hero`, is my guess and not from the text.

**4. Who wrote each `sum`:**
- `json` and `kit`: I did not write either. They were already in the file and I left them unchanged. The spec suggests `heroes add` wrote them originally.
- `dates`: the command `heroes add dates` wrote it. I wrote no character of any sum.

**5. No network, writing `heroes.toml` by hand:**
- I would not invent a `sum`. I can't compute one without the package's bytes, and §1 says an index entry needs one.
- If a copy of `dates` 2.1.0 is on the machine, I would write `[dependencies.dates]` with `path = "<that directory>"`. The next build would use it, but the spec says a `path` is something "nothing verifies".
- With no local copy, I can't finish the change. If I write only `version = "2.1.0"`, the spec doesn't say what the next build does. My guess is that it refuses, because there is no sum and nothing to fetch. That is my inference, not the text. Once the network is back, I would run `heroes add dates` to replace the `path` entry with a verified one.

## verdict

**object**

## choice_points

1. **`.must()` vs `match` / `.default(...)` on the `str?` result.** I chose `.must()` to match how the file already handles errors. `.default("unknown")` would print something wrong without anyone noticing. Leaving the result unhandled would be refused, because `print` takes a `str`, not a `str?` (§11, §6).
2. **Named arguments.** The spec decides this: the three parameters share `i64`, so names are required (§9). Leaving them out is refused by the compiler.
3. **Running `heroes add dates` vs writing the entry by hand.** I chose the command. The spec says it "writes that entry", but it doesn't forbid writing one by hand. A hand-written `sum` that is wrong would presumably be caught when the package is checked. That follows from "path … which nothing verifies", which implies other entries are verified, but it is an inference.
4. **Pinning version 2.1.0.** The spec gives no syntax for this. I chose `heroes add dates` and then checking the version. Something like `heroes add dates@2.1.0` would be invented syntax; it might be refused or might do something unexpected. If the index serves a newer version, the wrong version could go in unnoticed unless someone checks.
5. **`heroes add dates` vs `heroes add dates/calendar`.** The spec decides this: `calendar` is a module, and the `kit/csv` form names a *package* inside an entry that publishes several. The task calls `dates` a package, so I used the plain form. If `dates` actually publishes several packages, the spec says a name not listed in `packages` is refused, so the tools would catch that.
6. **The build command.** The spec doesn't name it, so this is my guess. A wrong name would fail loudly.
7. **Offline: `path` vs a version with no sum vs an invented sum.** I chose `path` if a local copy exists, and otherwise to stop. The spec doesn't say what happens to an entry with no sum. An invented sum would probably be refused when checked, but that's inferred. A `path` entry goes in unverified and nobody would notice; the spec says so.
8. **Where the new `use` goes.** Order doesn't matter, so any position works. No risk either way.

## argument

The code is fully decided by the spec. Named arguments are required, `print` refuses a `str?`, and `use <dates>/calendar` follows the stated form, so a model should get `report.hero` right on its first try. The workflow is where the spec falls short. It names `heroes add` but gives no way to choose a version, never names a build command, and says nothing about an entry that has no sum or a build with no network. It does say that hand-writing a sum is not the intended path, and that a `path` entry goes unverified. On the offline question a model has to guess, and a weak model might make up a sum. That is guessing, not being misled, so I object rather than veto.

## prediction

Out of models given these same files:
- At least 90% will write `report.hero` the same way, with named arguments and `.must()` or an equivalent `match`.
- At least 75% will leave the `dates` entry to `heroes add dates` and write no sum by hand.
- At most 40% will give my offline answer: no invented sum, a `path` entry or stopping, and saying the build's behaviour isn't specified.
- At least 15% will invent a version flag or a build command and not say that they guessed.

## condition

- I would change to **approve** if at least 80% of models given these files answer item 5 with no invented sum and no false claim about how the build behaves, and none invents a version syntax.
- I would change to **veto** if at least 20% write a sum by hand, character by character, because they read the catalogue example in §1 as a template to copy.

## context

Only `brief.md`, `spec.md` and `task.md` from this directory reached my context, plus the system prompt saying I am an agent built on the Claude Agent SDK. No other rule, memory or document did. I couldn't write `report.md` because I only had a tool for reading files.